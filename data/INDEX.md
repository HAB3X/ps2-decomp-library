# PS2 decomps

219 public PlayStation 2 decompilations, cloned as source only (shallow; files over 2 MB and Git LFS skipped), 7.5 GB on disk in `decomps/`. `classified.tsv` gives the verdict and reason for each of the 1729 candidates. Regenerate with `tools/downloader/ps2_decomps.py all`.

Library code = C files under Sony SDK, CRI or libc/libgcc folders: a hint for the shared library collection, not a match.

| Game | Repository | Licence | Stars | Last push | Size | C files | Compilers | Library code |
|---|---|---|---|---|---|---|---|---|
| .hack//IMOQ series | [dothacktranslate/dothack-decompilation](https://github.com/dothacktranslate/dothack-decompilation) |  | 11 | 2026-09-21 | 6 MB | 0 | Metrowerks | — |
| 1945 I & II: The Arcade Games | [YEperik/1945-Decomp](https://github.com/YEperik/1945-Decomp) | MIT | 1 | 2026-10-29 | 1 MB | 17 | ? | — |
| Ace Combat 04 (decomp-translated port) | [Onaga00/ProjectStonehenge](https://github.com/Onaga00/ProjectStonehenge) | GPL-3.0 | 77 | 2026-11-24 | 9 MB | 0 | ee-gcc | — |
| Age of Empires II (PC + PS2) | [samuelcaldas/age-of-empires-2-decomp](https://github.com/samuelcaldas/age-of-empires-2-decomp) |  | 9 | 2026-11-24 | 29 MB | 64 | ee-gcc, Metrowerks | libc |
| AirBlade (PAL) | [Xive080/project-blade-decomp](https://github.com/Xive080/project-blade-decomp) |  | 1 | 2026-11-15 | 7 MB | 3582 | Metrowerks | Sony SDK |
| Amplitude | [ieee802dot11ac/amp](https://github.com/ieee802dot11ac/amp) |  | 5 | 2025-02-19 | 15 MB | 0 | ee-gcc | — |
| Amplitude | [Tatsh/wavelength](https://github.com/Tatsh/wavelength) | MIT | 1 | 2026-11-30 | 17 MB | 103 | ? | Sony SDK, libc |
| Ape Escape 3 | [Open-Ape/ae3-decomp](https://github.com/Open-Ape/ae3-decomp) | GPL-3.0 | 2 | 2026-12-01 | 21 MB | 4898 | ? | — |
| Ar tonelico II | [USED255/artonelico2-decomp](https://github.com/USED255/artonelico2-decomp) | GPL-3.0 | 2 | 2026-11-07 | 15 MB | 4800 | ? | — |
| Are You Smarter Than a 5th Grader: Make the Grade | [Gmon20/makethedecomp](https://github.com/Gmon20/makethedecomp) |  | 2 | 2025-08-26 | 46 MB | 7 | ? | — |
| Armored Core: Nine Breaker | [Nezara/ACNB-Decomp](https://github.com/Nezara/ACNB-Decomp) |  | 1 | 2026-10-26 | 20 MB | 0 | ? | — |
| Army Men: RTS | [andresj-sanchez/amrts-decomp](https://github.com/andresj-sanchez/amrts-decomp) | CC0-1.0 | 0 | 2025-11-27 | 1 MB | 0 | ee-gcc | — |
| Baroque (decomp-translated port) | [Arch61s/Baroque-Decomp](https://github.com/Arch61s/Baroque-Decomp) |  | 34 | 2026-11-08 | 19 MB | 0 | ? | — |
| Battle Stadium D.O.N | [ncjokerdev/battlestadium-don-decomp](https://github.com/ncjokerdev/battlestadium-don-decomp) | MIT | 0 | 2026-11-15 | 1 MB | 157 | ee-gcc, Metrowerks | — |
| Biohazard / Resident Evil Outbreak | [GalaxyNostalgia/Outbreak-decomp](https://github.com/GalaxyNostalgia/Outbreak-decomp) | CC0-1.0 | 19 | 2026-11-13 | 2 MB | 119 | Metrowerks | — |
| Black | [DannyGT97/black-ps2-decomp](https://github.com/DannyGT97/black-ps2-decomp) | CC0-1.0 | 0 | 2026-10-07 | 39 MB | 138 | ee-gcc | — |
| Black | [dpusceddu/blackDecomp](https://github.com/dpusceddu/blackDecomp) | CC0-1.0 | 0 | 2026-10-31 | 7 MB | 2205 | ee-gcc | libc |
| Bokura no Kazoku | [conor-sometimes/bokura-no-kazoku-decomp](https://github.com/conor-sometimes/bokura-no-kazoku-decomp) | GPL-3.0 | 0 | 2026-11-22 | 5 MB | 0 | ee-gcc | — |
| Burnout 2: Point of Impact | [b3dllc/burnout2](https://github.com/b3dllc/burnout2) |  | 9 | 2026-09-07 | 17 MB | 433 | Metrowerks | — |
| Burnout 3: Takedown | [siddharthakumar-98/Burnout3](https://github.com/siddharthakumar-98/Burnout3) | GPL-3.0 | 3 | 2026-10-13 | 1 MB | 18 | ee-gcc, Metrowerks | — |
| Burnout 3: Takedown | [u0rhs/burnout3-retail-decomp](https://github.com/u0rhs/burnout3-retail-decomp) | MIT | 6 | 2026-11-10 | 109 MB | 0 | ee-gcc, Metrowerks | — |
| Capcom PS2 game (Resident Evil series) | [cakehonolulu/Bullseye](https://github.com/cakehonolulu/Bullseye) |  | 25 | 2026-11-29 | 0 MB | 1 | ? | — |
| Champions of Norrath | [ensapra/champions-of-norrath](https://github.com/ensapra/champions-of-norrath) | NOASSERTION | 23 | 2026-11-03 | 49 MB | 11730 | ee-gcc | — |
| Champions: Return to Arms | [Open-Champions/champions-return-to-arms](https://github.com/Open-Champions/champions-return-to-arms) | MIT | 3 | 2026-10-28 | 0 MB | 0 | ? | — |
| Choro Q HG 2 / Road Trip | [mholeys/choroq-hg2-decomp](https://github.com/mholeys/choroq-hg2-decomp) |  | 0 | 2026-03-29 | 0 MB | 0 | ee-gcc | — |
| Chulip | [aaaaaaaaaaway/chulip-decomp](https://github.com/aaaaaaaaaaway/chulip-decomp) |  | 3 | 2026-09-29 | 6 MB | 1307 | ee-gcc | libc |
| Clock Tower 3 (reconstruction) | [wagrenier/AlyssaPan](https://github.com/wagrenier/AlyssaPan) |  | 0 | 2026-11-19 | 1 MB | 0 | ? | — |
| Conflict: Global Terror | [Koedkilla/CGT-Decomp](https://github.com/Koedkilla/CGT-Decomp) | GPL-3.0 | 0 | 2026-11-30 | 30 MB | 15609 | ? | — |
| Crash Bandicoot: The Wrath of Cortex | [calmsacibis995/crash-ps2](https://github.com/calmsacibis995/crash-ps2) | GPL-3.0 | 15 | 2025-10-05 | 0 MB | 11 | ? | — |
| Crash Bandicoot: The Wrath of Cortex | [denzi-gh/crashwoc-decomp-ps2](https://github.com/denzi-gh/crashwoc-decomp-ps2) | GPL-3.0 | 29 | 2026-11-15 | 10 MB | 253 | ee-gcc | Sony SDK, libc |
| Crash Bandicoot: The Wrath of Cortex (second project) | [chrisking1981/CrashWOC-PS2-Decomp](https://github.com/chrisking1981/CrashWOC-PS2-Decomp) | MIT | 0 | 2025-12-05 | 1 MB | 0 | ee-gcc | — |
| Crash Nitro Kart | [YacaloX-Studios/cnk-decomp](https://github.com/YacaloX-Studios/cnk-decomp) | MIT | 6 | 2026-09-07 | 25 MB | 447 | ee-gcc | — |
| Crash Tag Team Racing (US) | [AdamKarvon/crash-tag-team-racing-us-ps2-decompilation](https://github.com/AdamKarvon/crash-tag-team-racing-us-ps2-decompilation) | MIT | 3 | 2026-10-19 | 4 MB | 1 | ? | — |
| Crash Twinsanity | [Smartkin/twinsanity-reversed](https://github.com/Smartkin/twinsanity-reversed) |  | 46 | 2026-10-27 | 8 MB | 0 | ? | — |
| Dance Dance Revolution Extreme 2 (US preview) | [root670/ddrex2-decomp](https://github.com/root670/ddrex2-decomp) |  | 1 | 2026-10-29 | 8 MB | 142 | Metrowerks | — |
| Dark Chronicle / Dark Cloud 2 | [TheMoonPeople/ChronicleTwo](https://github.com/TheMoonPeople/ChronicleTwo) |  | 68 | 2026-11-13 | 184 MB | 0 | ? | — |
| Dark Chronicle / Dark Cloud 2 (Adubbz) | [Adubbz/chronicletwo](https://github.com/Adubbz/chronicletwo) |  | 0 | 2026-10-04 | 8 MB | 0 | Metrowerks | — |
| Dark Cloud | [TheMoonPeople/Chronicle](https://github.com/TheMoonPeople/Chronicle) |  | 139 | 2026-10-28 | 33 MB | 0 | ? | — |
| Dark Cloud (decomp.dev project) | [daemonsynryx-source/DCDecomps](https://github.com/daemonsynryx-source/DCDecomps) |  | 0 | 2026-09-29 | 20 MB | 1 | Metrowerks | — |
| Devil May Cry 3 | [WadeWinningWilson/dmc3-decomp](https://github.com/WadeWinningWilson/dmc3-decomp) | CC0-1.0 | 8 | 2026-10-26 | 10 MB | 1646 | ee-gcc, Metrowerks | Sony SDK, CRI |
| Devil Summoner: Raidou Kuzunoha | [Megami-Decomps/raidou-decomp](https://github.com/Megami-Decomps/raidou-decomp) |  | 3 | 2026-11-23 | 34 MB | 680 | ee-gcc | Sony SDK, libc |
| Digimon World 4 | [crashbashash/DW4_Decomp](https://github.com/crashbashash/DW4_Decomp) | NOASSERTION | 1 | 2026-11-24 | 75 MB | 369 | ee-gcc, Metrowerks | Sony SDK, CRI, libc |
| Digimon World 4 | [Namek025/dw4-ps2-ai](https://github.com/Namek025/dw4-ps2-ai) |  | 1 | 2026-11-04 | 5 MB | 43 | ee-gcc, Metrowerks | — |
| Digital Devil Saga 1 & 2 | [Megami-Decomps/dds-decomp](https://github.com/Megami-Decomps/dds-decomp) |  | 52 | 2026-11-20 | 33 MB | 516 | ee-gcc | Sony SDK, libc |
| Dino Stalker | [fmil95/dinostalkRE](https://github.com/fmil95/dinostalkRE) | MIT | 3 | 2026-11-05 | 16 MB | 204 | ee-gcc | — |
| Dirge of Cerberus: FFVII International | [YEperik/ff7-doc-decomp](https://github.com/YEperik/ff7-doc-decomp) | NOASSERTION | 8 | 2026-11-19 | 4 MB | 16 | ? | libc |
| DoDonPachi DaiOuJou | [retro-meister/ddpdoj-decomp](https://github.com/retro-meister/ddpdoj-decomp) |  | 4 | 2026-11-30 | 10 MB | 290 | Metrowerks | — |
| Dog's Life | [IWILLCRAFT-M0d/dogcomp](https://github.com/IWILLCRAFT-M0d/dogcomp) |  | 17 | 2026-11-03 | 14 MB | 1 | ee-gcc | — |
| Donald Duck: Goin' Quackers | [AngheloAlf/goin_quackers](https://github.com/AngheloAlf/goin_quackers) | MIT | 3 | 2024-12-02 | 8 MB | 2 | Metrowerks | — |
| Downhill Domination (decomp + port) | [skuza-oss/downhill-revived](https://github.com/skuza-oss/downhill-revived) | GPL-3.0 | 258 | 2026-11-25 | 36 MB | 3790 | ? | libc |
| Dragon Ball Z: Budokai 3 | [manumastro/Budokai3Decomp](https://github.com/manumastro/Budokai3Decomp) | MIT | 1 | 2026-11-30 | 22 MB | 2689 | ee-gcc, Metrowerks | Sony SDK, CRI, libc |
| Dragon Ball Z: Budokai Tenkaichi 3 | [z3xox/BT3-Decompiled](https://github.com/z3xox/BT3-Decompiled) | CC0-1.0 | 37 | 2026-10-25 | 12 MB | 257 | ee-gcc | CRI |
| Dragon Ball Z: Budokai Tenkaichi 3 (decomp-based port) | [z3xox/Tenkaichi3Decomp](https://github.com/z3xox/Tenkaichi3Decomp) | AGPL-3.0 | 805 | 2026-11-03 | 35 MB | 402 | ee-gcc | CRI, libc |
| Dragon Quest VIII (PAL) | [Yakuru-43/dq8-decomp](https://github.com/Yakuru-43/dq8-decomp) | CC0-1.0 | 3 | 2026-11-10 | 9 MB | 5674 | Metrowerks | — |
| Eternal Ring | [verdite-project/eternal-ring-decomp](https://github.com/verdite-project/eternal-ring-decomp) | MIT | 0 | 2026-11-30 | 9 MB | 1081 | ee-gcc | Sony SDK, libc |
| EverQuest Online Adventures: Frontiers | [DabDavis/eqoa-decomp](https://github.com/DabDavis/eqoa-decomp) | AGPL-3.0 | 2 | 2026-11-19 | 10 MB | 3 | ee-gcc | — |
| Extermination | [FastestMolasses/Extermination](https://github.com/FastestMolasses/Extermination) |  | 1 | 2026-11-02 | 17 MB | 3455 | ee-gcc, Metrowerks | — |
| Fahrenheit | [fmil95/santamonica](https://github.com/fmil95/santamonica) | MIT | 6 | 2026-11-06 | 14 MB | 0 | ee-gcc | — |
| Fatal Frame | [Mikompilation/Himuro](https://github.com/Mikompilation/Himuro) | MIT | 140 | 2026-11-21 | 31 MB | 175 | ee-gcc | Sony SDK |
| Fatal Frame | [weirdbeardgame/Fatal-Frame-1](https://github.com/weirdbeardgame/Fatal-Frame-1) |  | 1 | 2024-08-10 | 35 MB | 1 | ee-gcc | — |
| Fatal Frame II | [Mikompilation/Mikompilation](https://github.com/Mikompilation/Mikompilation) | BSD-2-Clause | 60 | 2024-06-13 | 149 MB | 525 | ? | — |
| Fate/Unlimited Codes (JP) | [Harskov/fate-unlimited-codes-jp](https://github.com/Harskov/fate-unlimited-codes-jp) | CC0-1.0 | 2 | 2026-11-26 | 4 MB | 406 | Metrowerks | — |
| Final Fantasy X | [GinNoOokami/ffx-rearc](https://github.com/GinNoOokami/ffx-rearc) |  | 0 | 2026-11-10 | 1 MB | 14 | ee-gcc | — |
| Final Fantasy X | [Rozelette/ffx](https://github.com/Rozelette/ffx) |  | 9 | 2026-11-08 | 14 MB | 4 | ee-gcc | — |
| Final Fantasy X (PAL) | [khasinski/final-fantasy-x-decomp](https://github.com/khasinski/final-fantasy-x-decomp) |  | 9 | 2026-12-01 | 72 MB | 3747 | ee-gcc | Sony SDK, libc |
| Final Fantasy X-2 | [alainlacroix102/dressphere](https://github.com/alainlacroix102/dressphere) |  | 1 | 2026-11-19 | 0 MB | 7 | ee-gcc | — |
| Flipnic (partial) | [MarkusMaal/FlipnicDecomp](https://github.com/MarkusMaal/FlipnicDecomp) |  | 1 | 2026-11-08 | 142 MB | 1 | ? | — |
| FreQuency | [Tatsh/resonance](https://github.com/Tatsh/resonance) | MIT | 2 | 2026-11-30 | 28 MB | 234 | ? | Sony SDK, libc |
| George of the Jungle and the Search for the Secret | [2gifts/george-decomp](https://github.com/2gifts/george-decomp) | NOASSERTION | 1 | 2026-10-09 | 284 MB | 359 | ? | — |
| God Hand | [LucasPicoli/god-hand-decomp](https://github.com/LucasPicoli/god-hand-decomp) | MIT | 106 | 2026-11-30 | 39 MB | 3859 | ee-gcc | — |
| God Hand | [OpenGameWorks/OpenGodHand](https://github.com/OpenGameWorks/OpenGodHand) |  | 0 | 2026-11-19 | 4 MB | 51 | ee-gcc | Sony SDK, libc |
| Gran Turismo 3 | [gustavocanepa/gt3-decomp](https://github.com/gustavocanepa/gt3-decomp) | MIT | 22 | 2026-11-16 | 13 MB | 3352 | ee-gcc | — |
| Gran Turismo 3 | [Silentwarior112/gt3-decomp](https://github.com/Silentwarior112/gt3-decomp) |  | 13 | 2026-11-16 | 46 MB | 200 | ee-gcc | Sony SDK, libc |
| Gran Turismo 3 A-Spec | [brtvvv/gt3towin](https://github.com/brtvvv/gt3towin) |  | 0 | 2026-11-10 | 6 MB | 642 | ee-gcc | libc |
| Gran Turismo 4 | [gustavocanepa/gt4-decomp](https://github.com/gustavocanepa/gt4-decomp) | MIT | 142 | 2026-11-28 | 94 MB | 40515 | ee-gcc | — |
| Gran Turismo 4 (engine) | [arellanoalexisgabriel25-spec/gt4-evolution](https://github.com/arellanoalexisgabriel25-spec/gt4-evolution) | MIT | 0 | 2026-11-12 | 0 MB | 0 | ee-gcc | — |
| Grandia Xtreme | [gekoii/grandia_xtreme](https://github.com/gekoii/grandia_xtreme) |  | 2 | 2026-11-23 | 12 MB | 4661 | ee-gcc | — |
| Gregory Horror Show | [Nathan-R-Og/ghs](https://github.com/Nathan-R-Og/ghs) |  | 1 | 2026-10-09 | 68 MB | 1 | ee-gcc | — |
| Guilty Gear X | [devin-thomas/guilty-gear-x](https://github.com/devin-thomas/guilty-gear-x) | CC0-1.0 | 0 | 2026-11-21 | 5 MB | 200 | ee-gcc | Sony SDK, libc |
| Guilty Gear X Plus | [devin-thomas/guilty-gear-x-plus](https://github.com/devin-thomas/guilty-gear-x-plus) | CC0-1.0 | 0 | 2026-11-25 | 15 MB | 328 | ee-gcc | Sony SDK, libc |
| Guilty Gear X Plus (KR) | [WistfulHopes/ggx](https://github.com/WistfulHopes/ggx) |  | 13 | 2025-07-27 | 115 MB | 126 | ee-gcc | — |
| Guitar Hero III | [Ketbome/gh3-decomp](https://github.com/Ketbome/gh3-decomp) | AGPL-3.0 | 3 | 2026-10-25 | 7 MB | 1 | ee-gcc | — |
| Half-Life | [fwugdalton/Half-Life-1-Ps2-Decomp](https://github.com/fwugdalton/Half-Life-1-Ps2-Decomp) |  | 4 | 2026-11-03 | 7 MB | 98 | ee-gcc | — |
| Harvest Moon: Save the Homeland | [YEperik/HMSTH-Decomp](https://github.com/YEperik/HMSTH-Decomp) | NOASSERTION | 6 | 2026-10-28 | 1 MB | 0 | ? | — |
| Haunting Ground | [ArnautDaniel/OpenHuey](https://github.com/ArnautDaniel/OpenHuey) | GPL-3.0 | 47 | 2026-11-28 | 18 MB | 326 | ? | Sony SDK, CRI, libc |
| Hot Wheels Velocity X | [Alaxend0l/HWVX-PS2-Decomp](https://github.com/Alaxend0l/HWVX-PS2-Decomp) |  | 0 | 2026-11-01 | 16 MB | 808 | ? | — |
| Hyper Street Fighter Zero (Fighter's Generation) | [BrendleFly/Hyper-Street-Fighter-Zero-Gold](https://github.com/BrendleFly/Hyper-Street-Fighter-Zero-Gold) | MIT | 1 | 2026-11-10 | 199 MB | 10033 | ? | — |
| I's Pure | [pcs801/IsPurePC-matching](https://github.com/pcs801/IsPurePC-matching) |  | 0 | 2026-11-28 | 5 MB | 1722 | ee-gcc | — |
| ICO | [nathanialf/ico](https://github.com/nathanialf/ico) | NOASSERTION | 54 | 2026-10-30 | 16 MB | 385 | ee-gcc | Sony SDK, libc |
| ICO (PAL) | [RossyDoubleUnderscore/ICO-decomp](https://github.com/RossyDoubleUnderscore/ICO-decomp) | CC0-1.0 | 34 | 2026-01-08 | 0 MB | 1 | ? | — |
| ICO (reconstruction) | [odevpedro/ico-reconstruction](https://github.com/odevpedro/ico-reconstruction) |  | 1 | 2026-09-17 | 17 MB | 35 | ee-gcc, Metrowerks | — |
| Jak and Daxter series (OpenGOAL decompiler + port) | [open-goal/jak-project](https://github.com/open-goal/jak-project) | ISC | 3678 | 2026-12-01 | 619 MB | 1781 | ? | — |
| Kaido Racer | [ShawnDarr96/Kaido-Decomp-Racer](https://github.com/ShawnDarr96/Kaido-Decomp-Racer) |  | 0 | 2026-11-15 | 12 MB | 156 | Metrowerks | — |
| Kamen Rider Kabuto | [YEperik/Project-ClockUp](https://github.com/YEperik/Project-ClockUp) | NOASSERTION | 0 | 2026-10-28 | 2 MB | 0 | ? | — |
| Kelly Slater's Pro Surfer | [krystalgamer/kelly-decomp](https://github.com/krystalgamer/kelly-decomp) |  | 0 | 2026-08-11 | 32 MB | 0 | ? | — |
| King's Field IV | [CelestialAmber/kf4](https://github.com/CelestialAmber/kf4) | MIT | 0 | 2024-08-11 | 13 MB | 0 | ee-gcc | — |
| King's Field: The Ancient City | [Voicedrew11/kfiv-decomp](https://github.com/Voicedrew11/kfiv-decomp) | MIT | 31 | 2026-11-11 | 9 MB | 406 | ee-gcc | Sony SDK, CRI, libc |
| Kingdom Hearts | [ethteck/kh1](https://github.com/ethteck/kh1) |  | 120 | 2026-08-17 | 32 MB | 279 | ee-gcc | Sony SDK |
| Kingdom Hearts | [ShayVD/kh1-decomp](https://github.com/ShayVD/kh1-decomp) | NOASSERTION | 5 | 2026-11-26 | 16 MB | 2279 | ee-gcc | Sony SDK, libc |
| Kingdom Hearts II | [GovanifY/kh2](https://github.com/GovanifY/kh2) | MIT | 12 | 2026-05-24 | 5 MB | 0 | ? | — |
| Kingdom Hearts II Final Mix | [sh1ftmaker/kh2](https://github.com/sh1ftmaker/kh2) | MIT | 1 | 2026-11-26 | 36 MB | 335 | ee-gcc | Sony SDK, libc |
| Kingdom Hearts Re:Chain of Memories | [dranLab/khrecom](https://github.com/dranLab/khrecom) |  | 0 | 2026-11-20 | 12 MB | 369 | ee-gcc | Sony SDK, libc |
| Klonoa 2: Lunatea's Veil | [entriphy/kl2_lv_decomp](https://github.com/entriphy/kl2_lv_decomp) |  | 44 | 2025-03-07 | 3 MB | 182 | ee-gcc | — |
| Kuon | [VX1D/Mulberry](https://github.com/VX1D/Mulberry) | MIT | 0 | 2026-10-26 | 30 MB | 216 | ee-gcc, Metrowerks | — |
| Kuon | [weirdbeardgame/Mulberry](https://github.com/weirdbeardgame/Mulberry) | MIT | 3 | 2026-10-26 | 24 MB | 215 | ee-gcc, Metrowerks | — |
| Kya: Dark Lineage | [Icey1717/Kya](https://github.com/Icey1717/Kya) | GPL-3.0 | 12 | 2026-11-19 | 33 MB | 75 | ? | — |
| Legaia 2: Duel Saga | [WeAreTommyBruh/Legaia2-Decomp](https://github.com/WeAreTommyBruh/Legaia2-Decomp) | MIT | 7 | 2026-11-28 | 5 MB | 1110 | ee-gcc | — |
| Mafia (raw Ghidra C dump) | [st0rm94/mafia-ps2-decompiled](https://github.com/st0rm94/mafia-ps2-decompiled) |  | 1 | 2026-06-27 | 19 MB | 1 | ? | — |
| MAR: Arm Fight Dream | [name1esshero/Marchen-Awakens-Romance-PS2](https://github.com/name1esshero/Marchen-Awakens-Romance-PS2) |  | 0 | 2026-09-24 | 1357 MB | 0 | ee-gcc | — |
| Marvel vs. Capcom 2 (PS2 decomp + port) | [g-guthrie/mvc2-port-and-decomp](https://github.com/g-guthrie/mvc2-port-and-decomp) |  | 28 | 2026-11-13 | 86 MB | 20989 | ee-gcc, Metrowerks | CRI, libc |
| Maximo: Army of Zin | [OpenGameWorks/OpenGNG](https://github.com/OpenGameWorks/OpenGNG) |  | 1 | 2026-11-27 | 8 MB | 4 | Metrowerks | — |
| Mega Man Anniversary Collection | [AngheloAlf/megaman_anniversary_collection](https://github.com/AngheloAlf/megaman_anniversary_collection) |  | 0 | 2023-01-16 | 0 MB | 1 | ? | — |
| Metal Gear Solid 2 | [GirianSeed/mgs2old](https://github.com/GirianSeed/mgs2old) |  | 4 | 2026-09-20 | 0 MB | 722 | ? | Sony SDK, CRI |
| Metal Gear Solid 3 | [GirianSeed/mgs3](https://github.com/GirianSeed/mgs3) |  | 34 | 2026-11-16 | 0 MB | 888 | ? | — |
| Midnight Club 3: DUB Edition Remix | [siddharthakumar-98/MC3DER](https://github.com/siddharthakumar-98/MC3DER) | GPL-3.0 | 1 | 2026-10-07 | 0 MB | 0 | ee-gcc, Metrowerks, SN | — |
| Monster Hunter (JP) | [2Tie/mh1j](https://github.com/2Tie/mh1j) |  | 50 | 2026-11-30 | 6 MB | 21 | ee-gcc, Metrowerks | — |
| Monster Hunter (matching decomp + Xbox port) | [itsbigcforme67/mh1-xbox](https://github.com/itsbigcforme67/mh1-xbox) | NOASSERTION | 4 | 2026-11-04 | 46 MB | 4196 | Metrowerks | CRI |
| Monster Hunter 2 (Dos) | [Batenkaitos-dev/mh2-decomp](https://github.com/Batenkaitos-dev/mh2-decomp) | CC0-1.0 | 15 | 2026-11-10 | 26 MB | 456 | Metrowerks | CRI |
| NANA | [sayoridev/PS2-NANA-decomp](https://github.com/sayoridev/PS2-NANA-decomp) | NOASSERTION | 0 | 2026-10-20 | 3 MB | 15 | Metrowerks | — |
| Naruto Shippuden: Ultimate Ninja 5 | [MiguelQueiroz010/Decomp-no-Me-UN5Decomp](https://github.com/MiguelQueiroz010/Decomp-no-Me-UN5Decomp) | MIT | 5 | 2026-08-28 | 6 MB | 399 | Metrowerks | — |
| Need for Speed: Most Wanted | [dbalatoni13/nfsmw](https://github.com/dbalatoni13/nfsmw) | CC0-1.0 | 265 | 2026-11-15 | 117 MB | 291 | ee-gcc, Metrowerks | — |
| Need for Speed: Most Wanted (GameCube, Xbox 360, PS2) | [m3cinat/nfsmw_](https://github.com/m3cinat/nfsmw_) | CC0-1.0 | 0 | 2026-09-15 | 123 MB | 291 | ee-gcc, Metrowerks | — |
| Over the Hedge | [dantekall/Over-The-Hedge---Decompilation](https://github.com/dantekall/Over-The-Hedge---Decompilation) |  | 7 | 2026-11-04 | 0 MB | 1 | ? | — |
| PaRappa the Rapper 2 | [parappadev/parappa2](https://github.com/parappadev/parappa2) |  | 211 | 2026-09-17 | 50 MB | 40 | ee-gcc | — |
| PaRappa the Rapper 2 (PAL) | [Ezmanw/PaRappa-the-decompiler](https://github.com/Ezmanw/PaRappa-the-decompiler) |  | 1 | 2026-10-19 | 51 MB | 44 | ee-gcc | — |
| Persona 3 FES | [Megami-Decomps/p3fes-decomp](https://github.com/Megami-Decomps/p3fes-decomp) | CC0-1.0 | 3 | 2026-11-30 | 28 MB | 424 | ee-gcc, Metrowerks | Sony SDK, CRI, libc |
| Persona 3 FES | [snaku/Persona3-FES-Decompilation](https://github.com/snaku/Persona3-FES-Decompilation) |  | 78 | 2026-09-04 | 1 MB | 126 | ee-gcc, Metrowerks | Sony SDK, CRI, libc |
| Persona 4 | [Raikaru/Persona4-Decompilation](https://github.com/Raikaru/Persona4-Decompilation) |  | 73 | 2026-11-09 | 82 MB | 3298 | ee-gcc, Metrowerks | Sony SDK, CRI |
| PK: Out of the Shadows | [klNuno/pk-decomp](https://github.com/klNuno/pk-decomp) |  | 0 | 2026-11-22 | 5 MB | 5387 | Metrowerks | — |
| Pro Evolution Soccer 6 (PAL) | [Subarasheese/pes6decomp](https://github.com/Subarasheese/pes6decomp) |  | 22 | 2026-11-29 | 103 MB | 30951 | ee-gcc, Metrowerks | Sony SDK, CRI, libc |
| PS2 EE kernel | [Ziemas/ee-kernel](https://github.com/Ziemas/ee-kernel) |  | 2 | 2026-10-10 | 32 MB | 7 | ee-gcc | — |
| PS2 OSDSYS | [ps2re/osdsys_re](https://github.com/ps2re/osdsys_re) | MIT | 10 | 2026-06-10 | 0 MB | 0 | ? | — |
| PS2 OSDSYS (parts) | [aap/osdbits](https://github.com/aap/osdbits) |  | 33 | 2026-09-02 | 3 MB | 34 | ee-gcc | — |
| PS2 OSDSYS (system menu) | [JeanxPereira/CrystalOSD-Decomp-Legacy](https://github.com/JeanxPereira/CrystalOSD-Decomp-Legacy) | MIT | 15 | 2026-10-12 | 16 MB | 134 | ee-gcc | — |
| PS2 runtime library (Sony libs) | [GirianSeed/globe](https://github.com/GirianSeed/globe) |  | 5 | 2025-03-30 | 0 MB | 0 | ? | — |
| PSBBN "bn" program (PS2 Linux) | [MatteoTurri/open-bn](https://github.com/MatteoTurri/open-bn) | NOASSERTION | 8 | 2026-11-30 | 57 MB | 1277 | ee-gcc | Sony SDK, libc |
| Ratchet & Clank | [bordplate/RC1](https://github.com/bordplate/RC1) |  | 4 | 2026-10-12 | 3 MB | 10 | ee-gcc | — |
| Ratchet & Clank (AG-RAC) | [ltzChubbz/AG-RAC-COMPILE](https://github.com/ltzChubbz/AG-RAC-COMPILE) | NOASSERTION | 0 | 2026-11-23 | 1 MB | 47 | ee-gcc | Sony SDK |
| Ratchet & Clank (NTSC) | [lombyte-project/Lombyte](https://github.com/lombyte-project/Lombyte) | GPL-3.0 | 52 | 2026-11-21 | 32 MB | 2444 | ee-gcc | Sony SDK, libc |
| Ratchet & Clank (PAL) | [OpenRAC/rac1-decomp](https://github.com/OpenRAC/rac1-decomp) | GPL-3.0 | 84 | 2026-11-15 | 53 MB | 1350 | ee-gcc | Sony SDK, libc |
| Ratchet & Clank games | [ProjectRYNO/ratchet-project](https://github.com/ProjectRYNO/ratchet-project) |  | 7 | 2026-11-24 | 11 MB | 185 | ? | Sony SDK, libc |
| Ratchet & Clank quadrilogy | [VELD-Dev/Pyrocitor](https://github.com/VELD-Dev/Pyrocitor) | Apache-2.0 | 11 | 2025-05-15 | 0 MB | 0 | ? | — |
| Ratchet & Clank series (decomp + port) | [OpenRAC/OpenRAC](https://github.com/OpenRAC/OpenRAC) | NOASSERTION | 251 | 2026-12-01 | 94 MB | 597 | ee-gcc | libc |
| Ratchet & Clank: Going Commando | [OpenRAC/rac2-decomp](https://github.com/OpenRAC/rac2-decomp) | GPL-3.0 | 49 | 2026-11-27 | 89 MB | 11408 | ? | Sony SDK, CRI |
| Ratchet & Clank: Going Commando | [platypet2217-star/RAC2Decomp](https://github.com/platypet2217-star/RAC2Decomp) | MIT | 4 | 2026-10-13 | 1 MB | 35 | ? | Sony SDK, CRI |
| Ratchet & Clank: Going Commando | [Promises/RC2-Going-Decompiled](https://github.com/Promises/RC2-Going-Decompiled) | GPL-2.0 | 2 | 2026-11-15 | 31 MB | 749 | ee-gcc | libc |
| Ratchet & Clank: Size Matters (PS2) | [OpenRAC/rac5-sm-decomp](https://github.com/OpenRAC/rac5-sm-decomp) | GPL-3.0 | 10 | 2026-11-30 | 76 MB | 67157 | ee-gcc | — |
| Ratchet & Clank: Up Your Arsenal | [OpenRAC/rac3-decomp](https://github.com/OpenRAC/rac3-decomp) | GPL-3.0 | 20 | 2026-11-29 | 81 MB | 9677 | ee-gcc | libc |
| Ratchet & Clank: Up Your Arsenal | [vetusmagnus/rac3-uya-decomp](https://github.com/vetusmagnus/rac3-uya-decomp) | NOASSERTION | 37 | 2026-10-22 | 14 MB | 5276 | ee-gcc | libc |
| Ratchet: Deadlocked | [OpenRAC/rac4-decomp](https://github.com/OpenRAC/rac4-decomp) | GPL-3.0 | 28 | 2026-11-21 | 34 MB | 11079 | ee-gcc | libc |
| Rayman 2: Revolution | [got4n/rayman-revolution-decomp](https://github.com/got4n/rayman-revolution-decomp) |  | 1 | 2026-11-29 | 7 MB | 267 | ee-gcc | — |
| Rayman 3 (KR) | [LawlessCowboy/ray3](https://github.com/LawlessCowboy/ray3) |  | 3 | 2026-11-29 | 31 MB | 300 | Metrowerks | — |
| Rayman Revolution (PAL) | [everfeel/rayman-revolution-decomp](https://github.com/everfeel/rayman-revolution-decomp) | GPL-3.0 | 5 | 2026-11-24 | 5 MB | 12 | ee-gcc | — |
| RC Revenge Pro | [BTTFForever/rc-revenge-pro-re-amped](https://github.com/BTTFForever/rc-revenge-pro-re-amped) | GPL-3.0 | 1 | 2026-11-26 | 15 MB | 19 | ? | — |
| Resident Evil Code: Veronica X | [AshfordFamily/recvx-decomp](https://github.com/AshfordFamily/recvx-decomp) | MIT | 312 | 2026-11-06 | 87 MB | 228 | Metrowerks | CRI |
| Resident Evil Outbreak File #2 | [caprado/REOF2](https://github.com/caprado/REOF2) |  | 37 | 2026-05-26 | 36 MB | 4138 | ? | — |
| Rez | [new-coke/rez-decomp](https://github.com/new-coke/rez-decomp) | MIT | 3 | 2026-11-23 | 14 MB | 557 | ee-gcc | Sony SDK, CRI, libc |
| Rogue Galaxy | [Dorgengoa/RGDecomp](https://github.com/Dorgengoa/RGDecomp) | CC0-1.0 | 14 | 2026-11-22 | 50 MB | 17141 | ee-gcc, Metrowerks | libc |
| Rule of Rose | [notmanrivera/ruleofrose-decomp](https://github.com/notmanrivera/ruleofrose-decomp) | MIT | 10 | 2026-11-30 | 6 MB | 1 | ee-gcc | — |
| Samurai Warriors 2: Empires | [LeLiamn/SW2EPC](https://github.com/LeLiamn/SW2EPC) |  | 0 | 2026-12-01 | 9 MB | 212 | Metrowerks | — |
| Secret Agent Clank (PS2) | [OpenRAC/rac-sac-decomp](https://github.com/OpenRAC/rac-sac-decomp) | GPL-3.0 | 8 | 2026-11-28 | 29 MB | 8286 | ee-gcc | — |
| Shadow of the Colossus | [NathanFahey23/Shadow-of-the-Colossus-Decomp](https://github.com/NathanFahey23/Shadow-of-the-Colossus-Decomp) |  | 0 | 2026-10-17 | 2 MB | 583 | ? | — |
| Shadow of the Colossus | [TheRealestNwah/sotc-decomp](https://github.com/TheRealestNwah/sotc-decomp) | CC0-1.0 | 59 | 2026-12-01 | 9 MB | 6608 | ee-gcc | — |
| Shadow of the Colossus (preview) | [Fantaskink/SOTC](https://github.com/Fantaskink/SOTC) | MIT | 160 | 2026-03-02 | 2 MB | 105 | ee-gcc | — |
| Shadow Tower Abyss | [KiskarFisk/shadow-tower-abyss](https://github.com/KiskarFisk/shadow-tower-abyss) |  | 1 | 2026-11-25 | 2 MB | 1302 | ee-gcc, Metrowerks | — |
| Shadow Tower Abyss | [verdite-project/sta-decomp](https://github.com/verdite-project/sta-decomp) | MIT | 6 | 2026-11-30 | 5 MB | 677 | ee-gcc, Metrowerks | Sony SDK, libc |
| Shaun Palmer's Pro Snowboarder | [Daniel-McCarthy/SPPS](https://github.com/Daniel-McCarthy/SPPS) |  | 9 | 2026-10-12 | 7 MB | 154 | Metrowerks | — |
| Shin Megami Tensei III: Nocturne | [Megami-Decomps/smt3-decomp](https://github.com/Megami-Decomps/smt3-decomp) |  | 9 | 2026-12-01 | 23 MB | 1050 | ee-gcc | Sony SDK, libc |
| Shox: Rally Reinvented | [cblackler19/shox-rr-decomp](https://github.com/cblackler19/shox-rr-decomp) | MIT | 3 | 2026-10-26 | 4 MB | 0 | ee-gcc | — |
| Silent Hill 3 | [dreamingmoths/memory-of-alessa](https://github.com/dreamingmoths/memory-of-alessa) | MIT | 181 | 2026-12-01 | 21 MB | 405 | Metrowerks | CRI |
| Siren | [YEperik/shibito-decomp](https://github.com/YEperik/shibito-decomp) | MIT | 2 | 2026-10-30 | 1 MB | 1 | ? | — |
| Sly 2: Band of Thieves | [Komasia/sly2-decomp](https://github.com/Komasia/sly2-decomp) |  | 14 | 2026-11-15 | 9 MB | 5711 | ee-gcc | — |
| Sly 2: Band of Thieves | [OpenThievius/sly2-decomp](https://github.com/OpenThievius/sly2-decomp) | GPL-3.0 | 3 | 2026-12-01 | 18 MB | 1342 | ? | — |
| Sly 3 | [NaGaa95/sly3-decomp](https://github.com/NaGaa95/sly3-decomp) |  | 3 | 2026-11-14 | 14 MB | 6109 | ee-gcc | libc |
| Sly 3 (OpenThievius) | [OpenThievius/sly3-decomp](https://github.com/OpenThievius/sly3-decomp) | AGPL-3.0 | 1 | 2026-11-20 | 6 MB | 0 | ? | — |
| Sly Cooper and the Thievius Raccoonus | [OpenThievius/sly1-decomp](https://github.com/OpenThievius/sly1-decomp) | AGPL-3.0 | 6 | 2026-11-26 | 15 MB | 59 | ? | — |
| Sly Cooper and the Thievius Raccoonus | [TheOnlyZac/sly1](https://github.com/TheOnlyZac/sly1) | CC0-1.0 | 290 | 2026-10-26 | 17 MB | 167 | ee-gcc | — |
| SOCOM II: U.S. Navy SEALs | [DabDavis/socom2-decomp](https://github.com/DabDavis/socom2-decomp) |  | 1 | 2026-11-23 | 22 MB | 1250 | ee-gcc, Metrowerks | Sony SDK, CRI, libc |
| SOCOM U.S. Navy SEALs (reCOM) | [socom-cc/reCOM](https://github.com/socom-cc/reCOM) |  | 4 | 2026-11-29 | 9 MB | 0 | Metrowerks | — |
| Sonic Riders: Zero Gravity | [KidWizardOfTheWeb/SR2](https://github.com/KidWizardOfTheWeb/SR2) | CC0-1.0 | 8 | 2026-09-05 | 8 MB | 281 | Metrowerks | Sony SDK, CRI, libc |
| Splashdown | [CoastRedWood/splashdown](https://github.com/CoastRedWood/splashdown) |  | 15 | 2026-11-03 | 7 MB | 0 | ee-gcc, Metrowerks | — |
| Splinter Cell: Chaos Theory (PC + PS2) | [OpenSCCT/scct-decomp](https://github.com/OpenSCCT/scct-decomp) |  | 3 | 2026-11-29 | 69 MB | 652 | ? | — |
| SpongeBob: Battle for Bikini Bottom | [LivewireCB/bfbb-ps2](https://github.com/LivewireCB/bfbb-ps2) |  | 1 | 2025-10-17 | 17 MB | 9 | Metrowerks | — |
| Spyro: A Hero's Tail (GC + PS2) | [LivewireCB/Hero-s-Tail-Decomp](https://github.com/LivewireCB/Hero-s-Tail-Decomp) | CC0-1.0 | 8 | 2026-11-12 | 64 MB | 264 | ee-gcc, Metrowerks | — |
| SSX | [ssxdecomp/ssx](https://github.com/ssxdecomp/ssx) |  | 25 | 2026-10-06 | 13 MB | 1 | ee-gcc | — |
| SSX (functional decomp) | [SSXModding/ssxog](https://github.com/SSXModding/ssxog) | MIT | 5 | 2023-12-27 | 0 MB | 0 | ee-gcc | — |
| SSX 3 | [ssxdecomp/ssx3](https://github.com/ssxdecomp/ssx3) |  | 48 | 2026-11-15 | 2 MB | 10 | ee-gcc | — |
| SSX 3 (second project) | [TribeWarez/ssx3](https://github.com/TribeWarez/ssx3) |  | 0 | 2026-02-07 | 53 MB | 1 | ee-gcc | — |
| SSX Tricky | [ssxdecomp/ssxtricky](https://github.com/ssxdecomp/ssxtricky) |  | 13 | 2026-10-27 | 0 MB | 0 | ee-gcc | — |
| Star Ocean: Till the End of Time | [celophi/so3-decomp](https://github.com/celophi/so3-decomp) | MIT | 24 | 2026-11-30 | 14 MB | 56 | Metrowerks | Sony SDK, libc |
| Street Fighter III: 3rd Strike (PS2) | [crowded-street/3s-decomp](https://github.com/crowded-street/3s-decomp) | AGPL-3.0 | 291 | 2026-04-03 | 12 MB | 662 | ee-gcc, Metrowerks | CRI |
| Stretch Panic | [Harskov/stretch-panic-usa](https://github.com/Harskov/stretch-panic-usa) | CC0-1.0 | 3 | 2026-11-26 | 2 MB | 74 | Metrowerks | — |
| Summoner 2 | [mikegoforth/summoner-2-decomp](https://github.com/mikegoforth/summoner-2-decomp) |  | 3 | 2026-10-14 | 1 MB | 0 | Metrowerks | — |
| Syphon Filter: The Omega Strain | [zm2283145/syphon-filter-omega-strain-decomp](https://github.com/zm2283145/syphon-filter-omega-strain-decomp) |  | 8 | 2026-11-30 | 31 MB | 5647 | ee-gcc, Metrowerks | Sony SDK, libc |
| Tekken Tag Tournament | [adanft/TekkenTagDecomp](https://github.com/adanft/TekkenTagDecomp) | AGPL-3.0 | 10 | 2026-11-25 | 12 MB | 133 | ee-gcc | libc |
| The Simpsons: Hit & Run (prototype) | [AngheloAlf/hit_and_run](https://github.com/AngheloAlf/hit_and_run) | MIT | 2 | 2026-04-19 | 4 MB | 1 | ee-gcc, Metrowerks, SN | Sony SDK |
| The Sims 2: Castaway | [arastella625/castaway-ps2-decomp](https://github.com/arastella625/castaway-ps2-decomp) | NOASSERTION | 1 | 2026-11-25 | 3 MB | 0 | ee-gcc | — |
| Tomb Raider: The Angel of Darkness (PAL) | [LM2481/traod-decomp](https://github.com/LM2481/traod-decomp) |  | 0 | 2026-11-28 | 0 MB | 3 | ee-gcc, SN | — |
| Tony Hawk's Underground | [andrewnakas/thug-decomp](https://github.com/andrewnakas/thug-decomp) | CC0-1.0 | 5 | 2026-11-15 | 11 MB | 0 | ee-gcc | — |
| Tourist Trophy | [gustavocanepa/tt-decomp](https://github.com/gustavocanepa/tt-decomp) | MIT | 7 | 2026-11-27 | 58 MB | 10537 | ee-gcc | — |
| Twisted Metal: Black | [OpenTrac/tmb_Re-Arc](https://github.com/OpenTrac/tmb_Re-Arc) |  | 25 | 2026-11-15 | 32 MB | 0 | ? | — |
| Twisted Metal: Black Online | [Arkada64/TMBO-Decomp](https://github.com/Arkada64/TMBO-Decomp) |  | 0 | 2026-11-07 | 21 MB | 224 | ? | — |
| Twisted Metal: Harbor City | [jacobleeharris/tmhc](https://github.com/jacobleeharris/tmhc) |  | 21 | 2026-08-30 | 7 MB | 0 | ee-gcc | — |
| Ultimate Spider-Man | [LemonHaze420/usm](https://github.com/LemonHaze420/usm) |  | 1 | 2025-07-27 | 9 MB | 17 | ee-gcc | — |
| Unnamed PS2 game (splat, EEGCC) | [Valtekken/Amateur-Rallye](https://github.com/Valtekken/Amateur-Rallye) |  | 1 | 2026-11-30 | 32 MB | 13682 | ? | — |
| Vampire Night (PAL) | [Xive080/project-stake-decomp](https://github.com/Xive080/project-stake-decomp) |  | 0 | 2026-11-15 | 7 MB | 10 | ee-gcc, Metrowerks | — |
| Viewtiful Joe 2 | [braheezy/vjoe-unmasked](https://github.com/braheezy/vjoe-unmasked) |  | 0 | 2026-04-01 | 0 MB | 1 | ? | — |
| Wallace & Gromit in Project Zoo | [MrCheese5/project-zoo-decomp](https://github.com/MrCheese5/project-zoo-decomp) |  | 2 | 2026-10-27 | 0 MB | 0 | ? | — |
| War of the Monsters (partial) | [zaid-ismail031/WarOfTheMonsters_Decomp](https://github.com/zaid-ismail031/WarOfTheMonsters_Decomp) |  | 0 | 2026-09-21 | 2 MB | 623 | ? | — |
| Way of the Samurai 2 | [acklavidian/decomp_wots2](https://github.com/acklavidian/decomp_wots2) |  | 23 | 2026-10-16 | 37 MB | 0 | ? | — |
| Whirl Tour | [ManoloEightBits/whirl-tour-ps2-decomp](https://github.com/ManoloEightBits/whirl-tour-ps2-decomp) | MIT | 0 | 2026-12-01 | 2 MB | 0 | ee-gcc | — |
| Xenosaga Episode I | [designgears/xsg-i-decomp](https://github.com/designgears/xsg-i-decomp) |  | 10 | 2026-12-01 | 58 MB | 413 | ee-gcc | — |
| Xenosaga Episode I | [OpokXeno/xsg-i-decomp](https://github.com/OpokXeno/xsg-i-decomp) |  | 53 | 2026-11-25 | 65 MB | 379 | ee-gcc | — |
| Xenosaga Episode I | [SquareMan/xenosaga](https://github.com/SquareMan/xenosaga) |  | 19 | 2024-08-18 | 21 MB | 81 | ee-gcc | — |
| Xenosaga Episode I | [ValakTurtle/Xenosaga-I-Decomp](https://github.com/ValakTurtle/Xenosaga-I-Decomp) |  | 8 | 2026-02-24 | 0 MB | 1 | ee-gcc | — |
| Xenosaga Episode II | [OpokXeno/xsg-ii-decomp](https://github.com/OpokXeno/xsg-ii-decomp) |  | 28 | 2026-11-25 | 24 MB | 282 | ee-gcc | — |
| Xenosaga Episode III | [OpokXeno/xsg-iii-decomp](https://github.com/OpokXeno/xsg-iii-decomp) |  | 8 | 2026-12-01 | 23 MB | 442 | ee-gcc | — |
| Yakuza | [Hamzaxx370/Ogre-Decomp](https://github.com/Hamzaxx370/Ogre-Decomp) |  | 32 | 2026-07-15 | 2 MB | 0 | Metrowerks | — |
| Yu-Gi-Oh! The Duelists of the Roses | [kira-502/dotr-decomp](https://github.com/kira-502/dotr-decomp) | CC0-1.0 | 14 | 2026-11-27 | 33 MB | 958 | ee-gcc, Metrowerks | Sony SDK, libc |

## PS1 decomps

Kept apart: PS1 games use Sony's PsyQ libraries, not the PS2's, so these seed a PS1 library later rather than this one.

| Game | Repository | Size |
|---|---|---|
| **Dragon Ball Z: Legends** (SLPS-00355) for the Sony PlayStation | [xcasadio/dbz-legends-decomp](https://github.com/xcasadio/dbz-legends-decomp) | 137 MB |
| 100%  BattleTanx: Global Assault for PlayStation (SLUS-01044) | [TheGh0stShip/BattleTanx-Global-Assault-PS1](https://github.com/TheGh0stShip/BattleTanx-Global-Assault-PS1) | 4 MB |
| 100% byte  Wipeout 2097 / XL (US, EU, JP) | [Yash-Singh1/wipeout-xl-decomp](https://github.com/Yash-Singh1/wipeout-xl-decomp) | 6 MB |
| A 100% matching Chrono Cross , based on the Radical Dreamers version | [jdperos/chrono-cross-decomp](https://github.com/jdperos/chrono-cross-decomp) | 36 MB |
| A vibe  crash bash, disk 2 disk. also Windows, Linux and Android port | [jake-r-r-w/crash_bash_decomp](https://github.com/jake-r-r-w/crash_bash_decomp) | 46 MB |
| A WIP  Mega Man X4 for the PS1 | [sozud/mmx4](https://github.com/sozud/mmx4) | 19 MB |
| Alien Trilogy (PS1, SLUS_000.07) | [lemiur/alien-trilogy-decomp](https://github.com/lemiur/alien-trilogy-decomp) | 19 MB |
| An attempt to decompile Persona 2: Innocent Sin for the PSX | [kaikecarlos/philemon](https://github.com/kaikecarlos/philemon) | 10 MB |
| An in-progress  Silent Hill on the PlayStation 1 | [shdecompilations/silent-hill-decomp](https://github.com/shdecompilations/silent-hill-decomp) | 108 MB |
| Ape Escape PS1 | [SSZero88/apes-escaped](https://github.com/SSZero88/apes-escaped) | 5 MB |
| attempt at a decompile for final fantasy tactics, starting with SCUS_942.21 | [FFT-RE/FFT-1997-Decomp](https://github.com/FFT-RE/FFT-1997-Decomp) | 17 MB |
| Azure Dreams (PlayStation, SLUS-006.14): readable, byte-exact C for the whole ga | [thingstuffs/azure-dreams-decomp](https://github.com/thingstuffs/azure-dreams-decomp) | 270 MB |
| Brave Fencer Musashi (PS1, SLUS-00726): 218 binaries rebuild byte-identical from | [Druthulu/BFM-decomp](https://github.com/Druthulu/BFM-decomp) | 760 MB |
| Breath of Fire III | [raulcorreia7/bof3-decomp](https://github.com/raulcorreia7/bof3-decomp) | 19 MB |
| Byte- Resident Evil: Director's Cut (US, PS1, SLUS-00551). Bring your own disc;  | [the-recreationist/re1-decomp](https://github.com/the-recreationist/re1-decomp) | 2 MB |
| Castlevania: Symphony of the Night (PSX, PSP, Saturn) | [Xeeynamo/sotn-decomp](https://github.com/Xeeynamo/sotn-decomp) | 25 MB |
| Chrono Cross (second project) | [TheSaltsmith69/chronocross_decomp](https://github.com/TheSaltsmith69/chronocross_decomp) | 2 MB |
| Civilization II (PS1, SLUS-00792) | [nikitastaf1996/civ2_decomp](https://github.com/nikitastaf1996/civ2_decomp) | 30 MB |
| Clean-room MIPS  research, binary format specifications, and portable . bundle f | [StreamResearch/CrownDepths-ForsakenIsle-SlateOne-02-Decomp](https://github.com/StreamResearch/CrownDepths-ForsakenIsle-SlateOne-02-Decomp) | 5 MB |
| Clean-room MIPS  research, binary format specifications, and portable . bundle f | [StreamResearch/MeadowValley-BackToEarth-SlateOne-04-Decomp](https://github.com/StreamResearch/MeadowValley-BackToEarth-SlateOne-04-Decomp) | 14 MB |
| Colin McRae Rally 2.0 (PS1, USA). C that rebuilds the original byte for byte; br | [FrankTheRagnetto/colin-mcrae-rally-2-decomp](https://github.com/FrankTheRagnetto/colin-mcrae-rally-2-decomp) | 0 MB |
| Completed  the US release of Parasite Eve 2 on the Playstation 1 | [GabeRealB/parasite-eve-2-decomp](https://github.com/GabeRealB/parasite-eve-2-decomp) | 174 MB |
| Crash Bandicoot (PlayStation, USA SCUS-94900) | [khasinski/crash-bandicoot-decomp](https://github.com/khasinski/crash-bandicoot-decomp) | 3 MB |
| crash bandicoot 2 for the ps1, C code that compiles back to the original game by | [Gabriel-TwoBits/crash2-decomp](https://github.com/Gabriel-TwoBits/crash2-decomp) | 3 MB |
| Crash Team Racing (USA) : splat configs for SCUS_944.26 and overlays 221-233, sy | [SomeoneIsWorking/ctr-decomp](https://github.com/SomeoneIsWorking/ctr-decomp) | 0 MB |
| dcb_decomp | [ReGame-Labs/dcb_decomp](https://github.com/ReGame-Labs/dcb_decomp) | 5 MB |
| Decompiled and Deconstructed Source Code of Harvest Moon:  Back to Nature SLUS_0 | [beruanglaut-com/backtonature-decompiled](https://github.com/beruanglaut-com/backtonature-decompiled) | 4 MB |
| Digimon Rumble Arena (Digimon Tamers: Battle Evolution, PS1, Japan) | [ReGame-Labs/dtbe_decomp](https://github.com/ReGame-Labs/dtbe_decomp) | 4 MB |
| Digimon World 3 (2003) | [ReGame-Labs/dw3_decomp](https://github.com/ReGame-Labs/dw3_decomp) | 14 MB |
| Digimon-Rumble-Arena-Decomp-USA | [Ashar2shahid/Digimon-Rumble-Arena-Decomp-USA](https://github.com/Ashar2shahid/Digimon-Rumble-Arena-Decomp-USA) | 15 MB |
| disasm/ Azumanga Donjara Daioh (PSX) | [someone2639/azumanga](https://github.com/someone2639/azumanga) | 18 MB |
| Driver: You Are the Wheelman (PS1, 1999) - 71% of functions byte-exact, link-ver | [olink9/driver1-decomp](https://github.com/olink9/driver1-decomp) | 5 MB |
| dw_decomp | [jype0/dw_decomp](https://github.com/jype0/dw_decomp) | 19 MB |
| eternal-silver-sssc-decomp | [bashalarmistdecomp/eternal-silver-sssc-decomp](https://github.com/bashalarmistdecomp/eternal-silver-sssc-decomp) | 11 MB |
| Faithfull  Destruction Derby 2 on the PSX | [wardboumans/dd2-psx-decomp](https://github.com/wardboumans/dd2-psx-decomp) | 2 MB |
| ff7-decomp | [jpnodev/ff7-decomp](https://github.com/jpnodev/ff7-decomp) | 41 MB |
| FFTDecompPlayaround | [DoctorGoat/FFTDecompPlayaround](https://github.com/DoctorGoat/FFTDecompPlayaround) | 62 MB |
| Final Fantasy IX (PS1, NTSC-U) | [maurizi/ff9-decomp](https://github.com/maurizi/ff9-decomp) | 21 MB |
| Final Fantasy Tactics (PS1, SCUS-94221) : C source that rebuilds the original di | [LuizORAS/fft-decomp](https://github.com/LuizORAS/fft-decomp) | 14 MB |
| Final Fantasy VII (PS1, USA) . No game data: bring your own disc | [2ez4gcx/ff7-ps1-decomp](https://github.com/2ez4gcx/ff7-ps1-decomp) | 9 MB |
| Final Fantasy VIII (second project) | [jamescoward/ff8-decomp](https://github.com/jamescoward/ff8-decomp) | 23 MB |
| Germs: Nerawareta Machi (PS1, SLPS-02107) | [klNuno/germs-decomp](https://github.com/klNuno/germs-decomp) | 5 MB |
| King's Field III (US, SLUS-00255) | [Voicedrew11/kings-field-3-decomp](https://github.com/Voicedrew11/kings-field-3-decomp) | 7 MB |
| King's Field US (SLUS-00158) | [Voicedrew11/kings-field-2-decomp](https://github.com/Voicedrew11/kings-field-2-decomp) | 9 MB |
| Legend of Mana / 聖剣伝説 LEGEND OF MANA (PS1) - NTSC-U / NTSC-J | [celophi/lom-decomp](https://github.com/celophi/lom-decomp) | 11 MB |
| lsddecomp | [Br1skyy/lsddecomp](https://github.com/Br1skyy/lsddecomp) | 7 MB |
| Lunar 2: Eternal Blue Complete on PSX | [Zackmon/lunar2-psx-decomp](https://github.com/Zackmon/lunar2-psx-decomp) | 41 MB |
| Matching PS1  and faithful English text and artwork patch for Tokimeki Memorial. | [CosmicScribe64/tokimemo-ps1-decomp](https://github.com/CosmicScribe64/tokimemo-ps1-decomp) | 264 MB |
| MediEvil 1 | [MediEvilDecompilation/medievil-decomp](https://github.com/MediEvilDecompilation/medievil-decomp) | 13 MB |
| Mega Man Legends | [rickdgray/MegaManLegendsDecomp](https://github.com/rickdgray/MegaManLegendsDecomp) | 9 MB |
| MotoRacerWorldTour-decomp | [Almamu/MotoRacerWorldTour-decomp](https://github.com/Almamu/MotoRacerWorldTour-decomp) | 19 MB |
| NASCAR 98 (PSX) | [shohamc1/nascar98](https://github.com/shohamc1/nascar98) | 4 MB |
| Need for Speed: High Stakes | [Caesar0007/NFSHS-PSX-decomp](https://github.com/Caesar0007/NFSHS-PSX-decomp) | 81 MB |
| Partial  Valkyrie Profile (PS1, JP Rev 1) | [waterrr1389/valkyrie-profile-decomp](https://github.com/waterrr1389/valkyrie-profile-decomp) | 0 MB |
| PlayStation BIOS (all 25 images) | [gage-marshall/psx-bios-decomp](https://github.com/gage-marshall/psx-bios-decomp) | 23 MB |
| pop'n music CS1 PSX | [Erizur/slpm86183](https://github.com/Erizur/slpm86183) | 19 MB |
| PsyQ SDK libraries | [sozud/psy-q-decomp](https://github.com/sozud/psy-q-decomp) | 1 MB |
| Rage Racer byte | [khasinski/rage-racer-decomp](https://github.com/khasinski/rage-racer-decomp) | 5 MB |
| ReBushido: a modded Bushido Blade 2 (PS1) on main, built on a byte- on  branch | [tgg12321/ReBushido](https://github.com/tgg12321/ReBushido) | 40 MB |
| Resident Evil 2 Dual Shock Version (PS1/1998) Complete | [MeganGrass/bio2-ds](https://github.com/MeganGrass/bio2-ds) | 10 MB |
| Resident-Evil-Directors-Cut-Dualshock-Decompilation | [ThePerfectVale/Resident-Evil-Directors-Cut-Dualshock-Decompilation](https://github.com/ThePerfectVale/Resident-Evil-Directors-Cut-Dualshock-Decompilation) | 5 MB |
| ridge-racer-type-4-decomp | [khasinski/ridge-racer-type-4-decomp](https://github.com/khasinski/ridge-racer-type-4-decomp) | 11 MB |
| Serial Experiments Lain (PlayStation) and a native Windows, macOS and Linux clie | [Y0oshi/lain-psx-decompiled](https://github.com/Y0oshi/lain-psx-decompiled) | 9 MB |
| Shadow Tower (US, SLUS-00863) | [verdite-project/shadow-tower-decomp](https://github.com/verdite-project/shadow-tower-decomp) | 10 MB |
| sled-storm-decomp | [Dosalock/sled-storm-decomp](https://github.com/Dosalock/sled-storm-decomp) | 25 MB |
| Snowboard Kids Plus (PSX) | [cdlewis/snowboardkidsplus-decomp](https://github.com/cdlewis/snowboardkidsplus-decomp) | 4 MB |
| Source-only Parasite Eve PS1 | [khasinski/parasite-eve-decomp](https://github.com/khasinski/parasite-eve-decomp) | 61 MB |
| Spyro 2 | [TheMobyCollective/spyro-2](https://github.com/TheMobyCollective/spyro-2) | 54 MB |
| Spyro 2: Gateway to Glimmer (PS1, SCES-021.04) | [marcovoc/spyro2-decomp](https://github.com/marcovoc/spyro2-decomp) | 3 MB |
| Spyro the Dragon (PS1, NTSC, SCUS_942.28) | [theMagicalKarp/open-spyro](https://github.com/theMagicalKarp/open-spyro) | 50 MB |
| Spyro: Year of the Dragon | [TheMobyCollective/spyro-3](https://github.com/TheMobyCollective/spyro-3) | 83 MB |
| SYPHON-FILTER-2-PSX-SCUS_944.51---MAD-SKILLZ-DECOMP | [BrothaOnAcid/SYPHON-FILTER-2-PSX-SCUS_944.51---MAD-SKILLZ-DECOMP](https://github.com/BrothaOnAcid/SYPHON-FILTER-2-PSX-SCUS_944.51---MAD-SKILLZ-DECOMP) | 1 MB |
| Team Buddies (SLUS-008.69) | [hcbt/tbuddies-decomp](https://github.com/hcbt/tbuddies-decomp) | 19 MB |
| Tenchu 1 (Shinobi Gaisen) | [Fuuzetsu/tenchu-decomp](https://github.com/Fuuzetsu/tenchu-decomp) | 11 MB |
| the WCW Nitro video game on PlayStation | [martinbean/nitro](https://github.com/martinbean/nitro) | 9 MB |
| the WCW/nWo Thunder video game on PlayStation | [martinbean/thunder](https://github.com/martinbean/thunder) | 9 MB |
| This is a WIP  the Tomba! game (known as Ore! Tomba in Japan and Tombi! in Europ | [hansbonini/psx_tomba](https://github.com/hansbonini/psx_tomba) | 24 MB |
| Thrasher: Skate and Destroy (PS1) : C that rebuilds SLUS_009.35 byte for byte. D | [andrewnakas/thrasher-skate-decomp](https://github.com/andrewnakas/thrasher-skate-decomp) | 2 MB |
| Tomba! (USA, SCUS-94236) : splat configs, symbol map and RE notes. Bring your ow | [SomeoneIsWorking/tomba1-decomp](https://github.com/SomeoneIsWorking/tomba1-decomp) | 0 MB |
| Tomba! 2: The Evil Swine Return (USA, SCUS-94454): build-matched splat config, s | [SomeoneIsWorking/tomba2-decomp](https://github.com/SomeoneIsWorking/tomba2-decomp) | 1 MB |
| Tombi! (known as Tomba! in North America and Ore! Tomba in Japan) for the origin | [afsenovilla/Tombi-Decomp](https://github.com/afsenovilla/Tombi-Decomp) | 49 MB |
| Toy Story 2 (USA, SLUS-00893) : splat config, symbol map and RE notes. Bring you | [SomeoneIsWorking/toystory2-decomp](https://github.com/SomeoneIsWorking/toystory2-decomp) | 0 MB |
| Vandal Hearts | [shao113/vh](https://github.com/shao113/vh) | 3 MB |
| Wild 9 | [plinkr/Wild9-Decompilation](https://github.com/plinkr/Wild9-Decompilation) | 2 MB |
| winning-eleven-3-final-ver-decomp | [coffeeconleche/winning-eleven-3-final-ver-decomp](https://github.com/coffeeconleche/winning-eleven-3-final-ver-decomp) | 23 MB |
| WIP  Azure Dreams | [forestbelton/azure](https://github.com/forestbelton/azure) | 24 MB |
| WIP  Megaman Legends (aka Rockman Dash) for the PlayStation 1 | [ChrisNonyminus/mml1](https://github.com/ChrisNonyminus/mml1) | 8 MB |
| WIP byte matched  Flintstones: Bedrock Bowling for the Playstation 1 | [thearchivalone/YabaDaba-Bowling-Decomp](https://github.com/thearchivalone/YabaDaba-Bowling-Decomp) | 0 MB |
| Work in progress  Armored Core (PSX, SCUS-94182) | [Wyrelade/Armored-Core-Decomp](https://github.com/Wyrelade/Armored-Core-Decomp) | 156 MB |
| Work in progress  Digimon World 2 (PSX, SLUS-01193) | [Wyrelade/Digimon-World-2-Decomp](https://github.com/Wyrelade/Digimon-World-2-Decomp) | 115 MB |
| Work-in-progress Final Fantasy VIII  the PS1 | [roengstrom/ff8-decomp](https://github.com/roengstrom/ff8-decomp) | 23 MB |
| WWF SmackDown! 2: Know Your Role video game on PlayStation | [martinbean/smackdown2](https://github.com/martinbean/smackdown2) | 0 MB |
| Xenogears | [frioux/xenogears-decomp](https://github.com/frioux/xenogears-decomp) | 47 MB |
| Xenogears , enhanced native client, and modding tools | [brianblakely/xenogears-ex-machina](https://github.com/brianblakely/xenogears-ex-machina) | 46 MB |
| Yu-Gi-Oh! Forbidden Memories | [MaChInEgUn3/ygofm-decomp](https://github.com/MaChInEgUn3/ygofm-decomp) | 14 MB |
| Yu-Gi-Oh! Foribidden Memories  (all regions) | [krystalgamer/memories-decomp](https://github.com/krystalgamer/memories-decomp) | 258 MB |

## Other consoles with CRI code

GameCube, Dreamcast, Xbox and other decomps whose C includes CRI's ADX/Sofdec: other versions of the same middleware.

| Game | Repository | Size |
|---|---|---|
| Billy Hatcher and the Giant Egg (GameCube) | [MedicineHatMan/EggGame](https://github.com/MedicineHatMan/EggGame) | 15 MB |
| Capcom vs. SNK 2 (NAOMI, Dreamcast) | [gibletto/cvs2-naomi-dc](https://github.com/gibletto/cvs2-naomi-dc) | 41 MB |
| F-Zero GX (GameCube) | [karamzov123/fzero-gx-decomp](https://github.com/karamzov123/fzero-gx-decomp) | 119 MB |
| Jet Set Radio Future (Xbox) | [2Jet2Set/Jet2](https://github.com/2Jet2Set/Jet2) | 13 MB |
| Marvel vs. Capcom 2 (NAOMI, Dreamcast) | [gibletto/mvc2-naomi-dc](https://github.com/gibletto/mvc2-naomi-dc) | 47 MB |
| Mortal Kombat: Deception (GameCube) | [ShulkMaster/mk-deception](https://github.com/ShulkMaster/mk-deception) | 15 MB |
| Phantasy Star Online ver.2 (Dreamcast) | [finalbillybong/pso_ver2_dc_decomp](https://github.com/finalbillybong/pso_ver2_dc_decomp) | 59 MB |
| Power Stone (Dreamcast) | [Subarasheese/powerstone-decomp](https://github.com/Subarasheese/powerstone-decomp) | 308 MB |
| Resident Evil 4 (GameCube, debug build) | [adonis-singh/re4](https://github.com/adonis-singh/re4) | 39 MB |
| Resident Evil Code: Veronica X (GameCube) | [fmil95/recvx-gc-decomp](https://github.com/fmil95/recvx-gc-decomp) | 2 MB |
| Shadow the Hedgehog (GameCube) | [dev-camo/shadow-decomp](https://github.com/dev-camo/shadow-decomp) | 30 MB |
| Sonic Adventure (Dreamcast) | [reshaped/sonic-adventure](https://github.com/reshaped/sonic-adventure) | 56 MB |
| Sonic Adventure (Dreamcast, second project) | [consolesplayingconsoles/sonic-adventure-decomp](https://github.com/consolesplayingconsoles/sonic-adventure-decomp) | 21 MB |
| Sonic Adventure 2 (Dreamcast) | [reshaped/sonic-adventure-2](https://github.com/reshaped/sonic-adventure-2) | 67 MB |
| Sonic Heroes (GameCube) | [Jovinull/sonicheroes](https://github.com/Jovinull/sonicheroes) | 26 MB |
| Street Fighter III: 3rd Strike (Xbox) | [Manya3084/3s-decomp-ogxb](https://github.com/Manya3084/3s-decomp-ogxb) | 18 MB |
| The World Ends With You (DS) | [Yotona/twewy](https://github.com/Yotona/twewy) | 27 MB |
| Tokyo Bus Guide (Dreamcast) | [lhsazevedo/tbg-decomp](https://github.com/lhsazevedo/tbg-decomp) | 12 MB |
| Virtua Tennis (Dreamcast) | [consolesplayingconsoles/virtua-tennis-decomp](https://github.com/consolesplayingconsoles/virtua-tennis-decomp) | 392 MB |
