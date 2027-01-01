from pathlib import Path
import hashlib, re, shutil, zipfile

version = Path("VERSION").read_text().strip()
if not re.fullmatch(r"[0-9]+\.[0-9]+\.[0-9]+", version):
    raise ValueError("VERSION")
for file, marker in [("WoWTermina/WoWTermina.toc","## Version: "),("ui.h","WoW Termina    /    "),("main.c","WoWTermina/"),("update.h",'#define CURRENT L"')]:
    if marker + version not in Path(file).read_text():
        raise ValueError(file)
out = Path("dist")
out.mkdir(exist_ok=True)
app = out / f"WoW-Termina-{version}.exe"
shutil.copyfile("WoW-Termina.exe",app)
if app.read_bytes()[:2] != b"MZ":
    raise ValueError("Invalid Windows binary")
bundle = app.with_suffix(".zip")
with zipfile.ZipFile(bundle, "w", zipfile.ZIP_DEFLATED) as z:
    z.write(app,app.name)
    for file in ("Clock.tga","WoWTermina.lua","WoWTermina.toc"):
        z.write(Path("WoWTermina") / file)
    z.write("LICENSE.txt")
    z.write("README.md","README.txt")
with zipfile.ZipFile(bundle) as z:
    assert z.testzip() is None and z.read(app.name) == app.read_bytes()
for name in ("NOTES.md","VERSION"):
    shutil.copyfile(name,out/name)
(out/"SHA256SUMS.txt").write_text("".join(f"{hashlib.sha256(f.read_bytes()).hexdigest()}  {f.name}\n" for f in [app,bundle]))

import subprocess
if shutil.which('makensis'):
    from PIL import Image
    # Pack the existing Termina banner as the wizard's bitmap resource.
    Image.frombytes('RGB',(1920,640),Path('banner.bin').read_bytes(),'raw','BGR').crop((1050,0,1380,640)).resize((164,314)).save('clocktower.bmp')
    Image.open('icon.png').convert('RGBA').save('app.ico',format='ICO',bitmap_format='bmp',sizes=[(16,16),(32,32),(48,48)])
    subprocess.run(['makensis','-DVER='+version,'setup.nsi'],check=True)
    setup = out / f'WoW-Termina-Setup-{version}.exe'
    if not 1024 < setup.stat().st_size <= 16*1024*1024:
        raise ValueError('Unexpected setup size')
    with (out/'SHA256SUMS.txt').open('a') as hashes:
        hashes.write(f"{hashlib.sha256(setup.read_bytes()).hexdigest()}  {setup.name}\n")
