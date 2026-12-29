"""Build DockPups distributions using locally supplied, pinned upstream releases.
Python 3.11+ with Pillow. No network access. No execution of host applications.
"""
import argparse
import hashlib
import json
import plistlib
import struct
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED
from PIL import Image

ROOT = Path(__file__).resolve().parent
PACKS = ROOT / "packs"
PIN = {
    "macOS": "b5f41383f3d0d912ad444b45a3d412f1407f39f6c2a92dbe1edd4e1f434744c4",
    "Windows-x64": "0461d5af28d70641c35b2dae62410433386b85a2a068d316116f67e9af38e050",
}
WIN = "DockCatWin-v0.4.0-win-x64/"
SETTINGS = {"CatName":"麦芽", "UserSalutation":"主人", "SelectedAssetPackID":"golden-photo",
            "RemindersEnabled":False, "RestDurationMinimumSeconds":25,
            "RestDurationMaximumSeconds":65, "WalkDurationMinimumSeconds":25,
            "WalkDurationMaximumSeconds":55, "CatScalePercent":19}

def check(ok, message):
    if not ok:
        raise ValueError(message)

def sha(p):
    with p.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()

def validate():
    for name in ("golden-photo", "samoyed-photo","westie-photo"):
        folder = PACKS/name
        manifest = json.loads((folder/"manifest.json").read_text("utf8"))
        check(manifest["id"] == name, name)
        check((folder/"PHOTOS.txt").is_file(), name)
        check(len(list((folder/"poses").rglob("*.png"))) >= 6, name)
        check(manifest["canvas_width"] == manifest["canvas_height"] == 768, name)
        for pose in ("resting","transition","dialogue","held"):
            check(any((folder/manifest["poses"][pose]).glob("*.png")), pose)
        for icon in ("sleep","empty"):
            check((folder/manifest["app_icons"][icon]).is_file(), icon)
        walk = sorted((folder/"animations/walk").glob("*.png"))
        check([p.name for p in walk] == [f"walk_{n:02}.png" for n in range(1,13)], "walk order")
        check(len(set(map(sha,walk))) == 12, "duplicate frame")
        check(manifest["animations"]["walk"]["fps"] == 12, "fps")
        feet = []
        for p in sorted(folder.rglob("*.png")):
            with Image.open(p) as im:
                check(im.size == ((1024,1024) if p.parent.name=="app_icons" else (768,768)) and im.mode == "RGBA", p)
                alpha = im.getchannel("A")
                check(alpha.getextrema() == (0,255), p)
                l,t,r,b = alpha.getbbox()
                check(min(l,t,im.width-r,im.height-b) >= 5, f"cropped art: {p}")
                if p in walk:
                    feet.append(b)
        check(max(feet)-min(feet) <= 8, "foot drift")
        print(name, "OK", len(list(folder.rglob("*.png"))), "PNGs, foot range", min(feet),max(feet))
    with Image.open(ROOT/"preview.gif") as gif:
        check(gif.n_frames >= 12 and gif.info["loop"] == 0, "preview")

def pack_files():
    return sorted(f for f in PACKS.rglob("*") if f.is_file() and f.suffix in (".json",".png",".txt"))

def build(target, dist, upstream=None):
    filename = dist / ("DockPups-2.0-"+target+".zip")
    win = target == "Windows-x64"
    mac = target == "macOS"
    prefix = WIN if win else ""
    pets = prefix+"UserData/AssetPacks/" if win else "Packs/"
    preserved = {}
    if upstream:
        check(sha(upstream) == PIN[target], f"wrong {target} release hash")
    with ZipFile(filename,"w",ZIP_DEFLATED,compresslevel=6) as z:
        if upstream:
            # macOS ditto writes UTF-8 names without setting the ZIP UTF-8 bit.
            with ZipFile(upstream,"r",metadata_encoding="utf-8") as old:
                for entry in old.infolist():
                    data = old.read(entry)
                    preserved[entry.filename] = (hashlib.sha256(data).digest(),entry.external_attr >> 16)
                    z.writestr(entry, data)
        if win:
            z.writestr(WIN+"UserData/settings.json",json.dumps(SETTINGS,ensure_ascii=False,indent=2))
        for p in pack_files():
            z.write(p,pets+p.relative_to(PACKS).as_posix())
        for f in ("NOTICE.txt","LICENSE.txt","PHOTOS.txt","preview.gif"):
            z.write(ROOT/f, prefix+"DockPups-"+f)
        z.writestr(prefix+"00-安装说明.txt", (ROOT/"INSTALL.txt").read_text("utf8").encode("utf-8-sig"))
    with ZipFile(filename) as z:
        check(z.testzip() is None and len(z.namelist()) == len(set(z.namelist())), "zip test")
        for key,(digest,mode) in preserved.items():
            check(hashlib.sha256(z.read(key)).digest() == digest, key)
            check(z.getinfo(key).external_attr >> 16 == mode, key)
        for p in pack_files():
            check(z.read(pets+p.relative_to(PACKS).as_posix()) == p.read_bytes(), p)
        if win:
            exe=z.read(WIN+"DockCatWin.exe")
            offset=struct.unpack_from("<I",exe,60)[0]
            check(exe[offset:offset+6] == b"PE\0\0\x64\x86","Windows x64")
            selected=json.loads(z.read(WIN+"UserData/settings.json"))["SelectedAssetPackID"]
            check(selected=="golden-photo" and pets+selected+"/manifest.json" in z.namelist(), selected)
        if mac:
            base="DockCat.app/Contents/"
            info=plistlib.loads(z.read(base+"Info.plist"))
            binary=base+"MacOS/"+info["CFBundleExecutable"]
            check(z.getinfo(binary).external_attr >> 16 & 0o111, "Mac executable mode")
            mach=z.read(binary)
            check(mach[:8]==bytes.fromhex("cafebabe00000002"), "Universal app")
            check({struct.unpack_from(">I",mach,i)[0] for i in (8,28)} == {0x1000007,0x100000C},"architectures")
            check(info["LSMinimumSystemVersion"]=="12.0","OS version")
    print(filename.name, len(preserved), "upstream entries verified",sha(filename))
    return filename

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mac",type=Path,help="original DockCat.zip")
    parser.add_argument("--win",type=Path,help="original DockCatWin-v0.4.0-win-x64.zip")
    parser.add_argument("--out",type=Path,default=ROOT/"dist")
    args=parser.parse_args()
    validate()
    args.out.mkdir(parents=True,exist_ok=True)
    files=[build("Packs",args.out)]
    for target,f in (("macOS",args.mac),("Windows-x64",args.win)):
        if f:
            files.append(build(target,args.out,f))
    (args.out/"SHA256SUMS.txt").write_text("".join(sha(f)+"  "+f.name+"\n" for f in files),"ascii")
if __name__=="__main__":
    main()

