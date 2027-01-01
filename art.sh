set -e
inkscape brand.svg -o WoW-Termina.png -w 1560
inkscape icon.svg -o icon.png -w 256
convert Cidade.png -resize 1920x640! -depth 8 bgr:banner.bin
convert icon.png -define icon:auto-resize=256,64,48,32,16 WoW-Termina.ico
convert icon.png -resize 64x64 -flip -type TrueColorAlpha -depth 8 tga:WoWTermina/Clock.tga
