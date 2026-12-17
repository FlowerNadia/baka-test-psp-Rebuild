# Baka to Test to Shoukanjuu Portable Rebuild
An attempt to create an english patch for NPJH-50680 (バカとテストと召喚獣 Portable). 
This is a continuation of the parent github repo continuing their work
Join us on [Discord](https://discord.gg/7epHFB43nw)

Its been more than 10 years alraedy, I'am looking to have it at least in a working state.

Thanks to @ethanol and @FistingUranus from LifeBottle [Github](https://github.com/lifebottle/)
[WebPage](https://www.lifebottle.org/#/) for their work and continous support!!! <3 

If you want to contribute on this project for exposure or bragging rights send a message
to the aforementioned discord or look for @NadiaFlowers or @Ascrein_Hazard on it.
Some guides or more info on the project can be found on documentation channel (WIP)

this is a fan project, we run on love, coffee and depression

## Building and editing the patch

See [build instructions](docs/build.md) for dependencies, translation sources
and the `Insert.py` workflow. [Format notes](docs/formats.md) cover native text,
indexed graphics and menus. The current patch is [0.9pre](docs/0.9pre.md).

The [PSP code reference](research/baka-psp-decomp/README.md) contains named
function sources and subsystem notes for further game research.

## Project files
 
### Working directories

- `0_original`: original game files.
- `1_extracted`: extracted scripts and resources.
- `2_translated`: translation text and artwork.
- `3_patched`: rebuilt files for insertion.
- `4_build`: ISO, xdelta patch and build previews.

### Programmer Notes

| PSP_GAME\USRDIR\DATA | Notes |
| -------------------- | ----- |
| ed.pmf | Ending movie |
| ICON0.PNG | Save image |
| lt.bin | Story font |
| MOV_PR.pmf | Prologue rules crawl |
| op.pmf | Opening movie |
| PIC1.PNG | Game Image |
| pr.bin | Resident fonts and UI data |
| sc.cpk | Story and board scripts |
| se.acx | Sound effects? |
| union.cpk | Audio, textures and UI assets |
| vo.cpk | Scripted voices |

### Resources
| Tool | Notes |
| ---- | ----- |
| [Kuriimu2](https://github.com/FanTranslatorsInternational/Kuriimu2) | Unpack / Repack CPK files |

![](docs/screenshots/kuriimu2.png)
