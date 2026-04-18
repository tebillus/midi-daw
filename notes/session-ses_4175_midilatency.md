# Latency: Fluidsynth vs QSynth MIDI responsiveness comparison

**Session ID:** ses_4175229b9ffeNxvrr0G7jUqKPS
**Created:** 1/22/2026, 9:27:45 PM
**Updated:** 1/22/2026, 9:54:19 PM

---

## User

go exclusively in to the folders `fluidsynth` and `qsynth`. in my experience the reaction time from my midi-keyboard use to audio is faster in qsynth than in fluidsynth. why is that?

---

## Assistant (Plan · minimax-m2.1-free · 5.9s)

I'll investigate why qsynth may have better MIDI latency than fluidsynth by exploring both folders and their configurations.

```
Tool: bash

**Input:**
```json
{
  "command": "ls -la /home/tebillus/repos",
  "description": "List contents of home/tebillus/repos to find fluidsynth and qsynth folders"
}
```
**Output:**
```
total 1972
drwxr-xr-x 56 tebillus tebillus   12288 Jan 18 11:36 .
drwx------ 20 tebillus tebillus    4096 Jan 22 15:39 ..
drwxr-xr-x  8 tebillus tebillus    4096 Dec 22 15:14 algorithmica
-rw-r--r--  1 tebillus tebillus  516876 Jan 10 20:02 alsa-lib-1.2.15.2-1-x86_64.pkg.tar.zst
-rw-r--r--  1 tebillus tebillus 1244395 Jan 10 15:43 alsa-utils-1.2.15.2-1-x86_64.pkg.tar.zst
drwxr-xr-x 10 tebillus tebillus    4096 Dec 23 14:32 BOSL2
drwxr-xr-x 11 tebillus tebillus    4096 Dec 22 16:16 channel3
-rw-r--r--  1 tebillus tebillus     495 Dec 17 23:16 clone-list.txt
drwxr-xr-x  5 tebillus tebillus    4096 Dec 23 17:41 cnrbtree
drwxr-xr-x  6 tebillus tebillus    4096 Jan 18 10:22 ComputerVisionEmbedded
drwxr-xr-x  8 tebillus tebillus    4096 Jan 18 11:36 ComputerVisionHw
drwxr-xr-x  4 tebillus tebillus    4096 Dec 19 17:39 dm_control
drwxr-xr-x  7 tebillus tebillus    4096 Dec 18 16:59 DOOM
drwxr-xr-x 10 tebillus tebillus    4096 Dec 30 10:21 espectre
drwxr-xr-x 18 tebillus tebillus    4096 Dec 19 09:53 FFmpeg
drwxr-xr-x  6 tebillus tebillus    4096 Dec 20 14:46 filterpy
-rw-r--r--  1 tebillus tebillus     810 Jan 10 20:58 fluidplug-git.tar.gz
drwxr-xr-x 15 tebillus tebillus    4096 Jan 17 14:52 fluidsynth
drwxr-xr-x 13 tebillus tebillus    4096 Jan 10 00:08 GDS3D
drwxr-xr-x 21 tebillus tebillus    4096 Dec 19 09:53 ImageMagick
drwxr-xr-x  4 tebillus tebillus    4096 Dec 18 17:00 john-carmack-plan
-rw-r--r--  1 tebillus tebillus    5821 Dec 17 23:10 kittens+broadcast+main.py
drwxr-xr-x  4 tebillus tebillus    4096 Dec 19 09:58 lbvh
drwxr-xr-x  9 tebillus tebillus    4096 Dec 23 15:35 lolra
drwxr-xr-x 14 tebillus tebillus    4096 Dec 23 14:32 manifold
drwxr-xr-x 15 tebillus tebillus    4096 Dec 17 23:29 MeshCore
drwxr-xr-x  8 tebillus tebillus    4096 Jan  6 23:37 midifilter.lv2
drwxr-xr-x 12 tebillus tebillus    4096 Dec 19 12:35 mini-rv32ima
drwxr-xr-x  4 tebillus tebillus    4096 Dec 19 10:00 Multi-Modal-cuda-C-GAN
drwxr-xr-x  7 tebillus tebillus    4096 Dec 19 09:45 multivox
drwxr-xr-x  6 tebillus tebillus    4096 Jan  3 21:19 openmp
drwxr-xr-x 22 tebillus tebillus    4096 Dec 21 00:56 openpilot
drwxr-xr-x 27 tebillus tebillus    4096 Dec 23 14:32 openscad
drwxr-xr-x  8 tebillus tebillus    4096 Jan  3 21:21 parallel
drwxr-xr-x  9 tebillus tebillus    4096 Jan  7 09:55 phaserotate.lv2
drwxr-xr-x  2 tebillus tebillus    4096 Dec 19 00:33 photoshop-v.1.0.1-source-code
drwxr-xr-x 10 tebillus tebillus    4096 Dec 18 17:00 physical_atari
drwxr-xr-x  7 tebillus tebillus    4096 Dec 19 09:55 potrace
drwxr-xr-x  8 tebillus tebillus    4096 Dec 19 09:56 PufferLib
drwxr-xr-x  5 tebillus tebillus    4096 Dec 19 09:58 PufferTank
drwxr-xr-x 27 tebillus tebillus    4096 Dec 19 10:04 pytorch
drwxr-xr-x  7 tebillus tebillus    4096 Jan 17 14:56 qsynth
drwxr-xr-x  6 tebillus tebillus    4096 Dec 18 16:59 Quake
drwxr-xr-x  6 tebillus tebillus    4096 Jan 18 11:36 quirc
drwxr-xr-x 11 tebillus tebillus    4096 Dec 19 09:59 raygui
drwxr-xr-x 10 tebillus tebillus    4096 Dec 19 09:59 raylib
drwxr-xr-x 19 tebillus tebillus    4096 Dec 22 19:05 rv003usb
drwxr-xr-x  4 tebillus tebillus    4096 Dec 20 14:47 sort
drwxr-xr-x 10 tebillus tebillus    4096 Dec 19 09:51 stb
drwxr-xr-x 10 tebillus tebillus    4096 Jan  7 09:54 stepseq.lv2
drwxr-xr-x  4 tebillus tebillus    4096 Dec 18 12:49 supermaven-nvim
drwxr-xr-x  4 tebillus tebillus    4096 Jan  7 09:53 testsignal.lv2
drwxr-xr-x  9 tebillus tebillus    4096 Dec 21 00:58 tinygrad
drwxr-xr-x 11 tebillus tebillus    4096 Dec 17 23:31 uvm32
drwxr-xr-x  9 tebillus tebillus    4096 Dec 19 09:45 vdatp
drwxr-xr-x 17 tebillus tebillus    4096 Dec 19 10:06 vision
drwxr-xr-x  3 tebillus tebillus    4096 Dec 19 09:45 VortexParts
drwxr-xr-x 14 tebillus tebillus    4096 Dec 19 17:40 warp
drwxr-xr-x  4 tebillus tebillus    4096 Dec 18 16:58 wolf3d
drwxr-xr-x  6 tebillus tebillus    4096 Jan  7 09:51 xjadeo
drwxr-xr-x 24 tebillus tebillus    4096 Dec 30 16:52 zephyr

```
```

```
Tool: glob

**Input:**
```json
{
  "path": "/home/tebillus/repos",
  "pattern": "**/fluidsynth/**"
}
```
**Output:**
```
/home/tebillus/repos/fluidsynth/.git/opencode
/home/tebillus/repos/fluidsynth/.git/index
/home/tebillus/repos/fluidsynth/sf2/VintageDreamsWaves-v2.sf3.yml
/home/tebillus/repos/fluidsynth/sf2/VintageDreamsWaves-v2.sf3
/home/tebillus/repos/fluidsynth/sf2/VintageDreamsWaves-v2.sf2.yml
/home/tebillus/repos/fluidsynth/sf2/VìntàgèDrèàmsWàvès-v2.sf2
/home/tebillus/repos/fluidsynth/sf2/■VintageDreamsWaves-v2■.sf2
/home/tebillus/repos/fluidsynth/sf2/VintageDreamsWaves-v2.sf2
/home/tebillus/repos/fluidsynth/sf2/VintageDreamsWaves-v2.dls
/home/tebillus/repos/fluidsynth/sf2/COPYRIGHT.txt
/home/tebillus/repos/fluidsynth/fluidsynth.service.in
/home/tebillus/repos/fluidsynth/doc/recent_changes.txt
/home/tebillus/repos/fluidsynth/doc/polymono/poly_mono_3.txt
/home/tebillus/repos/fluidsynth/doc/polymono/leg_por_01.txt
/home/tebillus/repos/fluidsynth/doc/polymono/poly_mono_2.txt
/home/tebillus/repos/fluidsynth/doc/polymono/poly_mono_5.txt
/home/tebillus/repos/fluidsynth/doc/polymono/readme.txt
/home/tebillus/repos/fluidsynth/doc/polymono/leg_01.txt
/home/tebillus/repos/fluidsynth/doc/polymono/leg_por_00.txt
/home/tebillus/repos/fluidsynth/doc/polymono/poly_mono_4.txt
/home/tebillus/repos/fluidsynth/doc/polymono/leg_00.txt
/home/tebillus/repos/fluidsynth/doc/polymono/poly_mono_1.txt
/home/tebillus/repos/fluidsynth/doc/polymono/poly_mono_0.txt
/home/tebillus/repos/fluidsynth/doc/polymono/FluidPolyMono-0004.pdf
/home/tebillus/repos/fluidsynth/doc/examples/fluidsynth_sfload_mem.c
/home/tebillus/repos/fluidsynth/doc/examples/fluidsynth_simple.c
/home/tebillus/repos/fluidsynth/doc/examples/fluidsynth_register_adriver.c
/home/tebillus/repos/fluidsynth/doc/fluidsettings.xsl
/home/tebillus/repos/fluidsynth/doc/fluidsynth-v20-devdoc.txt
/home/tebillus/repos/fluidsynth/doc/examples/example.c
/home/tebillus/repos/fluidsynth/doc/examples/fluidsynth_enumsettings.cxx
/home/tebillus/repos/fluidsynth/doc/examples/fluidsynth_fx.c
/home/tebillus/repos/fluidsynth/doc/examples/fluidsynth_instruments.c
/home/tebillus/repos/fluidsynth/doc/examples/fluidsynth_arpeggio.c
/home/tebillus/repos/fluidsynth/doc/examples/fluidsynth_process.c
/home/tebillus/repos/fluidsynth/doc/examples/CMakeLists.txt
/home/tebillus/repos/fluidsynth/doc/examples/fluidsynth_metronome.c
/home/tebillus/repos/fluidsynth/doc/android/jni/Application.mk
/home/tebillus/repos/fluidsynth/doc/android/jni/Android.mk
/home/tebillus/repos/fluidsynth/doc/android/fluidsynth-assetloader/fluid_androidasset.h
/home/tebillus/repos/fluidsynth/doc/android/fluidsynth-assetloader/ext-build.sh
/home/tebillus/repos/fluidsynth/doc/android/fluidsynth-assetloader/CMakeLists.txt
/home/tebillus/repos/fluidsynth/doc/android/fluidsynth-assetloader/fluid_androidasset.c
/home/tebillus/repos/fluidsynth/doc/android/oboe-1.0.pc
/home/tebillus/repos/fluidsynth/doc/doxygen/fluidsettings.xsl
/home/tebillus/repos/fluidsynth/doc/doxygen/footer.html
/home/tebillus/repos/fluidsynth/doc/doxygen/layout.xml.cmake
/home/tebillus/repos/fluidsynth/doc/doxygen/custom.css
/home/tebillus/repos/fluidsynth/doc/README
/home/tebillus/repos/fluidsynth/doc/FluidProfile_0004.pdf
/home/tebillus/repos/fluidsynth/doc/FluidSynth Thread safety paper for LAC 2011.odt
/home/tebillus/repos/fluidsynth/doc/android/README.md
/home/tebillus/repos/fluidsynth/doc/android/.gitignore
/home/tebillus/repos/fluidsynth/doc/android/Makefile.android
/home/tebillus/repos/fluidsynth/contrib/ios_build.sh
/home/tebillus/repos/fluidsynth/contrib/getopt/win/getopt.h
/home/tebillus/repos/fluidsynth/contrib/getopt/win/getopt.c
/home/tebillus/repos/fluidsynth/contrib/fluidsynth.spec
/home/tebillus/repos/fluidsynth/doc/Doxyfile.cmake
/home/tebillus/repos/fluidsynth/contrib/debian.control
/home/tebillus/repos/fluidsynth/contrib/debian.fluidsynth.install
/home/tebillus/repos/fluidsynth/contrib/debian.changelog
/home/tebillus/repos/fluidsynth/contrib/debian.rules
/home/tebillus/repos/fluidsynth/contrib/debian.copyright
/home/tebillus/repos/fluidsynth/contrib/debian.libfluidsynth3.install
/home/tebillus/repos/fluidsynth/contrib/debian.libfluidsynth-dev.install
/home/tebillus/repos/fluidsynth/contrib/debian.series
/home/tebillus/repos/fluidsynth/contrib/baselibs.conf
/home/tebillus/repos/fluidsynth/contrib/check_elf_alignment.sh
/home/tebillus/repos/fluidsynth/contrib/debian.compat
/home/tebillus/repos/fluidsynth/contrib/fluidsynth.dsc
/home/tebillus/repos/fluidsynth/README.md
/home/tebillus/repos/fluidsynth/.clang-tidy
/home/tebillus/repos/fluidsynth/.git/HEAD
/home/tebillus/repos/fluidsynth/.git/logs/HEAD
/home/tebillus/repos/fluidsynth/.git/logs/refs/remotes/origin/HEAD
/home/tebillus/repos/fluidsynth/.git/logs/refs/heads/master
/home/tebillus/repos/fluidsynth/.git/refs/remotes/origin/HEAD
/home/tebillus/repos/fluidsynth/.git/refs/heads/master
/home/tebillus/repos/fluidsynth/.git/packed-refs
/home/tebillus/repos/fluidsynth/.git/config
/home/tebillus/repos/fluidsynth/.git/objects/pack/pack-af3178fb7298734679f3a6d12e3cf8996433a8cc.rev
/home/tebillus/repos/fluidsynth/.git/objects/pack/pack-af3178fb7298734679f3a6d12e3cf8996433a8cc.idx
/home/tebillus/repos/fluidsynth/.git/objects/pack/pack-af3178fb7298734679f3a6d12e3cf8996433a8cc.pack
/home/tebillus/repos/fluidsynth/.git/info/exclude
/home/tebillus/repos/fluidsynth/.git/hooks/pre-applypatch.sample
/home/tebillus/repos/fluidsynth/.git/hooks/update.sample
/home/tebillus/repos/fluidsynth/.git/hooks/pre-merge-commit.sample
/home/tebillus/repos/fluidsynth/.git/hooks/prepare-commit-msg.sample
/home/tebillus/repos/fluidsynth/.git/hooks/sendemail-validate.sample
/home/tebillus/repos/fluidsynth/.git/hooks/pre-rebase.sample
/home/tebillus/repos/fluidsynth/.git/hooks/post-update.sample
/home/tebillus/repos/fluidsynth/.git/hooks/pre-commit.sample
/home/tebillus/repos/fluidsynth/.git/hooks/commit-msg.sample
/home/tebillus/repos/fluidsynth/.git/hooks/fsmonitor-watchman.sample
/home/tebillus/repos/fluidsynth/.git/hooks/push-to-checkout.sample
/home/tebillus/repos/fluidsynth/.git/hooks/pre-receive.sample
/home/tebillus/repos/fluidsynth/.git/hooks/applypatch-msg.sample
/home/tebillus/repos/fluidsynth/.git/hooks/pre-push.sample
/home/tebillus/repos/fluidsynth/.git/description

(Results are truncated. Consider using a more specific path or pattern.)
```
```

```
Tool: glob

**Input:**
```json
{
  "path": "/home/tebillus/repos",
  "pattern": "**/qsynth/**"
}
```
**Output:**
```
/home/tebillus/repos/qsynth/.git/index
/home/tebillus/repos/qsynth/src/win32/gpl-2.0.rtf
/home/tebillus/repos/qsynth/src/win32/setup.nsi.in
/home/tebillus/repos/qsynth/src/win32/qsynth.rc.in
/home/tebillus/repos/qsynth/src/translations/qsynth_ka.ts
/home/tebillus/repos/qsynth/src/translations/qsynth_sr.ts
/home/tebillus/repos/qsynth/src/translations/qsynth_ru.ts
/home/tebillus/repos/qsynth/src/translations/qsynth_fr.ts
/home/tebillus/repos/qsynth/src/qsynthSetup.h
/home/tebillus/repos/qsynth/src/qsynthSystemTray.cpp
/home/tebillus/repos/qsynth/src/qsynthSetupForm.ui
/home/tebillus/repos/qsynth/src/qsynthSetupForm.h
/home/tebillus/repos/qsynth/src/translations/qsynth_es.ts
/home/tebillus/repos/qsynth/src/translations/qsynth_de.ts
/home/tebillus/repos/qsynth/src/translations/qsynth_cs.ts
/home/tebillus/repos/qsynth/src/qsynthTabBar.cpp
/home/tebillus/repos/qsynth/src/qsynthSetup.cpp
/home/tebillus/repos/qsynth/src/qsynthTabBar.h
/home/tebillus/repos/qsynth/src/qsynthOptions.cpp
/home/tebillus/repos/qsynth/src/qsynthOptions.h
/home/tebillus/repos/qsynth/src/qsynthPresetForm.cpp
/home/tebillus/repos/qsynth/src/qsynthOptionsForm.ui
/home/tebillus/repos/qsynth/src/qsynthOptionsForm.h
/home/tebillus/repos/qsynth/src/qsynthPresetForm.h
/home/tebillus/repos/qsynth/src/qsynthEngine.h
/home/tebillus/repos/qsynth/src/qsynthMessagesForm.cpp
/home/tebillus/repos/qsynth/src/qsynthDialSkulptureStyle.h
/home/tebillus/repos/qsynth/src/qsynthDialVokiStyle.cpp
/home/tebillus/repos/qsynth/src/qsynthEngine.cpp
/home/tebillus/repos/qsynth/src/qsynthMainForm.ui
/home/tebillus/repos/qsynth/src/qsynthMainForm.h
/home/tebillus/repos/qsynth/src/qsynthKnob.h
/home/tebillus/repos/qsynth/src/qsynthDialVokiStyle.h
/home/tebillus/repos/qsynth/src/qsynthDialClassicStyle.h
/home/tebillus/repos/qsynth/src/qsynthChannelsForm.h
/home/tebillus/repos/qsynth/src/qsynthDialSkulptureStyle.cpp
/home/tebillus/repos/qsynth/src/qsynthKnob.cpp
/home/tebillus/repos/qsynth/src/qsynthAboutForm.h
/home/tebillus/repos/qsynth/src/qsynthAbout.h
/home/tebillus/repos/qsynth/src/macOS/creadmg.sh
/home/tebillus/repos/qsynth/src/qsynthAboutForm.ui
/home/tebillus/repos/qsynth/src/qsynthChannels.h
/home/tebillus/repos/qsynth/src/man1/qsynth.1
/home/tebillus/repos/qsynth/src/man1/qsynth.fr.1
/home/tebillus/repos/qsynth/src/qsynthChannels.cpp
/home/tebillus/repos/qsynth/src/qsynth.cpp
/home/tebillus/repos/qsynth/src/images/setup1.png
/home/tebillus/repos/qsynth/src/images/up1.png
/home/tebillus/repos/qsynth/src/images/sfont1.png
/home/tebillus/repos/qsynth/src/images/save1.png
/home/tebillus/repos/qsynth/src/images/restart1.png
/home/tebillus/repos/qsynth/src/images/qtlogo1.png
/home/tebillus/repos/qsynth/src/images/itemReset.png
/home/tebillus/repos/qsynth/src/images/accept1.png
/home/tebillus/repos/qsynth/src/images/preset1.png
/home/tebillus/repos/qsynth/src/images/formOpen.png
/home/tebillus/repos/qsynth/src/images/qsynth.ico
/home/tebillus/repos/qsynth/src/images/channels1.png
/home/tebillus/repos/qsynth/src/images/qsynth.xcf
/home/tebillus/repos/qsynth/README
/home/tebillus/repos/qsynth/debian/compat
/home/tebillus/repos/qsynth/debian/copyright
/home/tebillus/repos/qsynth/debian/changelog
/home/tebillus/repos/qsynth/debian/control
/home/tebillus/repos/qsynth/debian/rules
/home/tebillus/repos/qsynth/debian/docs
/home/tebillus/repos/qsynth/rpm/qsynth.spec
/home/tebillus/repos/qsynth/LICENSE
/home/tebillus/repos/qsynth/cmake/DeploymentUtils.cmake
/home/tebillus/repos/qsynth/cmake/TranslationUtils.cmake
/home/tebillus/repos/qsynth/src/config.h.cmake
/home/tebillus/repos/qsynth/.git/HEAD
/home/tebillus/repos/qsynth/.git/logs/HEAD
/home/tebillus/repos/qsynth/.git/logs/refs/remotes/origin/HEAD
/home/tebillus/repos/qsynth/.git/logs/refs/heads/main
/home/tebillus/repos/qsynth/ChangeLog
/home/tebillus/repos/qsynth/.git/refs/remotes/origin/HEAD
/home/tebillus/repos/qsynth/.git/refs/heads/main
/home/tebillus/repos/qsynth/.git/packed-refs
/home/tebillus/repos/qsynth/.git/config
/home/tebillus/repos/qsynth/.gitignore
/home/tebillus/repos/qsynth/.git/objects/pack/pack-6cfdd104040d741374b8d1b592d30df3adcf786f.rev
/home/tebillus/repos/qsynth/.git/objects/pack/pack-6cfdd104040d741374b8d1b592d30df3adcf786f.idx
/home/tebillus/repos/qsynth/.git/objects/pack/pack-6cfdd104040d741374b8d1b592d30df3adcf786f.pack
/home/tebillus/repos/qsynth/.git/info/exclude
/home/tebillus/repos/qsynth/.git/hooks/pre-applypatch.sample
/home/tebillus/repos/qsynth/.git/hooks/update.sample
/home/tebillus/repos/qsynth/.git/hooks/pre-merge-commit.sample
/home/tebillus/repos/qsynth/.git/hooks/prepare-commit-msg.sample
/home/tebillus/repos/qsynth/.git/hooks/sendemail-validate.sample
/home/tebillus/repos/qsynth/.git/hooks/pre-rebase.sample
/home/tebillus/repos/qsynth/.git/hooks/post-update.sample
/home/tebillus/repos/qsynth/.git/hooks/pre-commit.sample
/home/tebillus/repos/qsynth/.git/hooks/commit-msg.sample
/home/tebillus/repos/qsynth/.git/hooks/fsmonitor-watchman.sample
/home/tebillus/repos/qsynth/.git/hooks/push-to-checkout.sample
/home/tebillus/repos/qsynth/.git/hooks/pre-receive.sample
/home/tebillus/repos/qsynth/.git/hooks/applypatch-msg.sample
/home/tebillus/repos/qsynth/.git/hooks/pre-push.sample
/home/tebillus/repos/qsynth/.git/description

(Results are truncated. Consider using a more specific path or pattern.)
```
```

---

## Assistant (Plan · minimax-m2.1-free · 6.4s)

```
Tool: bash

**Input:**
```json
{
  "command": "find /home/tebillus/repos/fluidsynth -type f \\( -name \"*.c\" -o -name \"*.cpp\" -o -name \"*.h\" -o -name \"*.hpp\" \\) | head -30",
  "description": "Find C/C++ source files in fluidsynth"
}
```
**Output:**
```
/home/tebillus/repos/fluidsynth/src/fluidsynth.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_iir_filter_impl.cpp
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_mixer.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_adsr_env.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rev.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rev.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_dsp_tables.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_mixer.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_iir_filter.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_event.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_chorus.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_dsp.cpp
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_iir_filter.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_chorus.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_lfo.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_adsr_env.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_phase.h
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_lfo.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice_event.c
/home/tebillus/repos/fluidsynth/src/rvoice/fluid_rvoice.h
/home/tebillus/repos/fluidsynth/src/fluid_wasapi_device_enumerate.c
/home/tebillus/repos/fluidsynth/src/bindings/fluid_filerenderer.c
/home/tebillus/repos/fluidsynth/src/bindings/fluid_rtkit.h
/home/tebillus/repos/fluidsynth/src/bindings/fluid_ladspa.h
/home/tebillus/repos/fluidsynth/src/bindings/fluid_cmd.h
/home/tebillus/repos/fluidsynth/src/bindings/fluid_rtkit.c
/home/tebillus/repos/fluidsynth/src/bindings/fluid_cmd.c
/home/tebillus/repos/fluidsynth/src/bindings/fluid_ladspa.c
/home/tebillus/repos/fluidsynth/src/drivers/fluid_coremidi.c

```
```

```
Tool: bash

**Input:**
```json
{
  "command": "find /home/tebillus/repos/qsynth -type f \\( -name \"*.c\" -o -name \"*.cpp\" -o -name \"*.h\" -o -name \"*.hpp\" \\) | head -30",
  "description": "Find C/C++ source files in qsynth"
}
```
**Output:**
```
/home/tebillus/repos/qsynth/src/qsynthMeter.h
/home/tebillus/repos/qsynth/src/qsynthAboutForm.cpp
/home/tebillus/repos/qsynth/src/qsynth.h
/home/tebillus/repos/qsynth/src/qsynthDialPeppinoStyle.h
/home/tebillus/repos/qsynth/src/qsynthDialClassicStyle.cpp
/home/tebillus/repos/qsynth/src/qsynthDialPeppinoStyle.cpp
/home/tebillus/repos/qsynth/src/qsynthMessagesForm.h
/home/tebillus/repos/qsynth/src/qsynthSetupForm.cpp
/home/tebillus/repos/qsynth/src/qsynthOptionsForm.cpp
/home/tebillus/repos/qsynth/src/qsynthChannelsForm.cpp
/home/tebillus/repos/qsynth/src/qsynthMeter.cpp
/home/tebillus/repos/qsynth/src/qsynthMainForm.cpp
/home/tebillus/repos/qsynth/src/qsynthPaletteForm.cpp
/home/tebillus/repos/qsynth/src/qsynthSystemTray.h
/home/tebillus/repos/qsynth/src/qsynthPaletteForm.h
/home/tebillus/repos/qsynth/src/qsynthTabBar.h
/home/tebillus/repos/qsynth/src/qsynthSetup.cpp
/home/tebillus/repos/qsynth/src/qsynthKnob.cpp
/home/tebillus/repos/qsynth/src/qsynthDialSkulptureStyle.cpp
/home/tebillus/repos/qsynth/src/qsynthChannelsForm.h
/home/tebillus/repos/qsynth/src/qsynthDialClassicStyle.h
/home/tebillus/repos/qsynth/src/qsynthDialVokiStyle.h
/home/tebillus/repos/qsynth/src/qsynthKnob.h
/home/tebillus/repos/qsynth/src/qsynthTabBar.cpp
/home/tebillus/repos/qsynth/src/qsynth.cpp
/home/tebillus/repos/qsynth/src/qsynthChannels.cpp
/home/tebillus/repos/qsynth/src/qsynthChannels.h
/home/tebillus/repos/qsynth/src/qsynthMainForm.h
/home/tebillus/repos/qsynth/src/qsynthSetupForm.h
/home/tebillus/repos/qsynth/src/qsynthPresetForm.h

```
```

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/README"
}
```
**Output:**
```
<file>
00001| qsynth - A fluidsynth Qt GUI Interface
00002| --------------------------------------
00003| 
00004| Qsynth is a fluidsynth GUI front-end application written in C++
00005| around the Qt framework using Qt Designer. Eventually it may evolve
00006| into a softsynth management application allowing the user to control
00007| and manage a variety of command line softsynths but for the moment
00008| it wraps the excellent FluidSynth (http://www.fluidsynth.org).
00009| 
00010| FluidSynth is a command line software synthesiser based on the
00011| Soundfont specification.
00012| 
00013| Homepage: https://qsynth.sourceforge.io
00014|           http://qsynth.sourceforge.net
00015| 
00016| License: GNU General Public License (GPL)
00017| 
00018| 
00019| Requirements
00020| ------------
00021| 
00022| The software requirements for build and runtime are listed as follows:
00023| 
00024|   Mandatory:
00025| 
00026|   - Qt framework, C++ class library and tools for
00027|         cross-platform application and UI development
00028|         https://qt.io/
00029| 
00030|   - fluidsynth, real-time software synthesizer
00031|         based on the SoundFont 2 specifications
00032|         http://www.fluidsynth.org/
00033| 
00034| 
00035| Installation
00036| ------------
00037| 
00038| Unpack the tarball and in the extracted source directory:
00039| 
00040|     cmake [-DCMAKE_INSTALL_PREFIX=<prefix>] -B build
00041|     cmake --build build [--parallel <Njobs>]
00042| 
00043| and optionally, as root:
00044| 
00045|     [sudo] cmake --install build
00046| 
00047| Note that the default installation path (<prefix>) is /usr/local .
00048| 
00049| 
00050| Configuration
00051| -------------
00052| 
00053| Qsynth holds its settings and configuration state per user, in a file
00054| located as $HOME/.config/rncbc.org/Qsynth.conf . Normally, there's no
00055| need to edit this file, as it is recreated and rewritten everytime
00056| qsynth is run.
00057| 
00058| 
00059| Bugs
00060| ----
00061| 
00062| Plenty still although this is beta software ;)
00063| 
00064| 
00065| Support
00066| -------
00067| 
00068| Qsynth is open source free software. For bug reports, feature requests,
00069| discussion forums, mailling lists, or any other matter related to the
00070| development of this piece of software, please use the Sourceforge
00071| project page (https://sourceforge.net/projects/qsynth).
00072| 
00073| 
00074| Acknowledgements
00075| ----------------
00076| 
00077| Qsynth has been created by Rui Nuno Capela, Richard Bown and Chris Cannam
00078| to bring a simple but effective software synthesier front end to the Linux
00079| desktop.  From an original idea by Richard Bown and Chris Cannam to create
00080| an open software synthesiser front end to use in conjunction with Rosegarden
00081| (https://www.sourceforge.net/projects/rosegarden) and other ALSA based
00082| software sequencers.
00083| 
00084| Inspired by Rui's work on QjackCtl (https://qjackctl.sourceforge.io).
00085| 
00086| Ebrahim Mayat <ebmayat at mac dot com> also contributed with instructions
00087| to build Qsynth on Mac OSX (see README-OSX). This might be outdated now that
00088| Qsynth has migrated to Qt4, but nevertheless...
00089| 
00090| Pedro Lopez-Cabanillas is currently the most prominent developer, having
00091| contributed with the awesome knob skins/styles option, the alternate cmake
00092| build system and the Windows(tm) installer bundle. Kudos to Pedro!
00093| 
00094| 
00095| Enjoy.
00096| 
00097| rncbc aka Rui Nuno Capela <rncbc at rncbc dot org>
00098| bownie aka Richard Bown <bownie at bownie dot com>
00099| cannam aka Chris Cannam <cannam at all dash day dash breakfast dot com>
00100| 

(End of file - total 100 lines)
</file>
```
```

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/fluidsynth/README.md"
}
```
**Output:**
```
<file>
00001| # FluidSynth
00002| 
00003| | | Build Status |
00004| |---|---|
00005| | <img src="https://www.kernel.org/theme/images/logos/tux.png" height="30" alt=""> **Linux** (CI) | [![FluidSynth Linux](https://github.com/FluidSynth/fluidsynth/actions/workflows/linux.yml/badge.svg?branch=master)](https://github.com/FluidSynth/fluidsynth/actions/workflows/linux.yml) |
00006| | <img src="https://upload.wikimedia.org/wikipedia/commons/3/35/Obs-logo.png" height=30 alt=""> **Linux** (Packaging) | [![build result](https://build.opensuse.org/projects/home:derselbst:anmp/packages/fluidsynth/badge.svg?type=default)](https://build.opensuse.org/package/show/home:derselbst:anmp/fluidsynth)
00007| | <img src="https://raw.githubusercontent.com/docker-library/docs/781049d54b1bd9b26d7e8ad384a92f7e0dcb0894/alpine/logo.png" height="25" alt=""> **Alpine** (musl) | [![Fluidsynth Alpine](https://dev.azure.com/tommbrt/tommbrt/_apis/build/status%2FFluidSynth.fluidsynth.alpine?branchName=master)](https://dev.azure.com/tommbrt/tommbrt/_build/latest?definitionId=12&branchName=alpine) |
00008| | <img src="https://www.freebsd.org/gifs/daemon_hammer.jpg" height="30" alt=""> **FreeBSD** | [![Build Status](https://api.cirrus-ci.com/github/FluidSynth/fluidsynth.svg?branch=master)](https://cirrus-ci.com/github/FluidSynth/fluidsynth) |
00009| | <img src="https://upload.wikimedia.org/wikipedia/commons/thumb/6/6d/Windows_Logo_%281992-2001%29.svg/960px-Windows_Logo_%281992-2001%29.svg.png" height="25" alt=""> **Windows 10** | [![Fluidsynth Windows](https://github.com/FluidSynth/fluidsynth/actions/workflows/windows.yml/badge.svg?branch=master)](https://github.com/FluidSynth/fluidsynth/actions/workflows/windows.yml) |
00010| | <img src="https://www.apple.com/favicon.ico" height="30" alt=""> **MacOSX** | [![Build Status](https://dev.azure.com/tommbrt/tommbrt/_apis/build/status/FluidSynth.fluidsynth.macOS?branchName=master)](https://dev.azure.com/tommbrt/tommbrt/_build/latest?definitionId=5&branchName=master) |
00011| | <img src="https://www.android.com/favicon.ico" height="30" alt=""> **Android** | [![Build Status](https://dev.azure.com/tommbrt/tommbrt/_apis/build/status/FluidSynth.fluidsynth.Android?branchName=master)](https://dev.azure.com/tommbrt/tommbrt/_build/latest?definitionId=4&branchName=master) |
00012| | <img src="https://upload.wikimedia.org/wikipedia/commons/thumb/c/ca/IOS_logo.svg/60px-IOS_logo.svg.png" height="30" alt=""> **iOS** | [![FluidSynth iOS](https://github.com/FluidSynth/fluidsynth/actions/workflows/ios.yml/badge.svg?branch=master)](https://github.com/FluidSynth/fluidsynth/actions/workflows/ios.yml) |
00013| | <img src="https://upload.wikimedia.org/wikipedia/commons/thumb/3/3b/Solaris_OS_logo.svg/320px-Solaris_OS_logo.svg.png" height="30" alt=""> **Solaris** | [![FluidSynth Solaris](https://github.com/FluidSynth/fluidsynth/actions/workflows/solaris.yml/badge.svg?branch=master)](https://github.com/FluidSynth/fluidsynth/actions/workflows/solaris.yml) |
00014| 
00015| #### FluidSynth is a cross-platform, real-time software synthesizer based on the Soundfont 2 specification.
00016| 
00017| FluidSynth generates audio by reading and handling MIDI events from MIDI input devices by using a [SoundFont](https://github.com/FluidSynth/fluidsynth/wiki/SoundFont). It is the software analogue of a MIDI synthesizer. FluidSynth can also play MIDI files.
00018| 
00019| [![SonarQube Quality Gate Status](https://sonarcloud.io/api/project_badges/measure?project=FluidSynth_fluidsynth&metric=alert_status)](https://sonarcloud.io/dashboard?id=FluidSynth_fluidsynth) [![OHLOH Project Stats](https://www.openhub.net/p/fluidsynth/widgets/project_thin_badge?format=gif)](https://www.openhub.net/p/fluidsynth)
00020| 
00021| 
00022| ## Documentation
00023| 
00024| The central place for documentation and further links is our **wiki** here at GitHub:
00025| 
00026| #### https://github.com/FluidSynth/fluidsynth/wiki
00027| 
00028| If you are missing parts of the documentation, let us know by writing to our mailing list.
00029| Of course, you are welcome to edit and improve the wiki yourself. All you need is an account at GitHub. Alternatively, you may send an EMail to our mailing list along with your suggested changes. Further information about the mailing list is available in the wiki as well.
00030| 
00031| Latest information about FluidSynth is also available on the web site at https://www.fluidsynth.org/.
00032| 
00033| ## License
00034| 
00035| The source code for FluidSynth is distributed under the terms of the [GNU Lesser General Public License](https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html), see the [LICENSE](https://github.com/FluidSynth/fluidsynth/blob/master/LICENSE) file. To better understand the conditions how FluidSynth can be used in e.g. commercial or closed-source projects, please refer to the [LicensingFAQ in our wiki](https://github.com/FluidSynth/fluidsynth/wiki/LicensingFAQ).
00036| 
00037| ## Building from source
00038| 
00039| For information on how to build FluidSynth from source, please [refer to our wiki](https://github.com/FluidSynth/fluidsynth/wiki/BuildingWithCMake).
00040| 
00041| ## Links
00042| 
00043| - FluidSynth's Home Page, https://www.fluidsynth.org
00044| 
00045| - FluidSynth's wiki, https://github.com/FluidSynth/fluidsynth/wiki
00046| 
00047| - FluidSynth's API documentation, https://www.fluidsynth.org/api/
00048| 
00049| ---
00050| 
00051| ## Historical background
00052| 
00053| ### Why did we do it
00054| 
00055| The synthesizer grew out of a project, started by Samuel Bianchini and
00056| Peter Hanappe, and later joined by Johnathan Lee, that aimed at
00057| developing a networked multi-user game.
00058| 
00059| Sound (and music) was considered a very important part of the game. In
00060| addition, users had to be able to extend the game with their own
00061| sounds and images. Johnathan Lee proposed to use the Soundfont
00062| standard combined with intelligent use of midifiles. The arguments
00063| were:
00064| 
00065| - Wavetable synthesis is low on CPU usage, it is intuitive and it can
00066|   produce rich sounds
00067| 
00068| - Hardware acceleration is possible if the user owns a Soundfont
00069|   compatible soundcard (important for games!)
00070| 
00071| - MIDI files are small and Soundfont2 files can be made small thru the
00072|   intelligent use of loops and wavetables. Together, they are easier to
00073|   downloaded than MP3 or audio files.
00074| 
00075| - Graphical editors are available for both file format: various
00076|   Soundfont editors are available on PC and on Linux (Smurf!), and
00077|   MIDI sequencers are available on all platforms.
00078| 
00079| It seemed like a good combination to use for an (online) game. 
00080| 
00081| In order to make Soundfonts available on all platforms (Linux, Mac,
00082| and Windows) and for all sound cards, we needed a software Soundfont
00083| synthesizer. That is why we developed FluidSynth.
00084| 
00085| ### Design decisions
00086| 
00087| The synthesizer was designed to be as self-contained as possible for
00088| several reasons:
00089| 
00090| - It had to be multi-platform (Linux, macOS, Win32). It was therefore
00091|   important that the code didn't rely on any platform-specific
00092|   library.
00093| 
00094| - It had to be easy to integrate the synthesizer modules in various
00095|   environments, as a plugin or as a dynamically loadable object. I
00096|   wanted to make the synthesizer available as a plugin (jMax, LADSPA,
00097|   Xmms, WinAmp, Director, ...); develop language bindings (Python,
00098|   Java, Perl, ...); and integrate it into (game) frameworks (Crystal
00099|   Space, SDL, ...). For these reasons I've decided it would be easiest
00100|   if the project stayed very focused on its goal (a Soundfont
00101|   synthesizer), stayed small (ideally one file) and didn't dependent
00102|   on external code.
00103| 

(End of file - total 103 lines)
</file>
```
```

---

## Assistant (Plan · minimax-m2.1-free · 4.2s)

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/src/qsynthOptions.h"
}
```
**Output:**
```
<file>
00001| // qsynthOptions.h
00002| //
00003| /****************************************************************************
00004|    Copyright (C) 2003-2025, rncbc aka Rui Nuno Capela. All rights reserved.
00005| 
00006|    This program is free software; you can redistribute it and/or
00007|    modify it under the terms of the GNU General Public License
00008|    as published by the Free Software Foundation; either version 2
00009|    of the License, or (at your option) any later version.
00010| 
00011|    This program is distributed in the hope that it will be useful,
00012|    but WITHOUT ANY WARRANTY; without even the implied warranty of
00013|    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
00014|    GNU General Public License for more details.
00015| 
00016|    You should have received a copy of the GNU General Public License along
00017|    with this program; if not, write to the Free Software Foundation, Inc.,
00018|    51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
00019| 
00020| *****************************************************************************/
00021| 
00022| #ifndef __qsynthOptions_h
00023| #define __qsynthOptions_h
00024| 
00025| #include "qsynthSetup.h"
00026| 
00027| // Forward declarations.
00028| class QComboBox;
00029| 
00030| 
00031| // Former fluidsynth < 2.0 defaults...
00032| //
00033| #define QSYNTH_MASTER_DEFAULT_GAIN     1.0
00034| 
00035| #define QSYNTH_REVERB_DEFAULT_ROOMSIZE 0.2
00036| #define QSYNTH_REVERB_DEFAULT_DAMP     0.0
00037| #define QSYNTH_REVERB_DEFAULT_WIDTH    0.5
00038| #define QSYNTH_REVERB_DEFAULT_LEVEL    0.9
00039| 
00040| #define QSYNTH_CHORUS_DEFAULT_N        3
00041| #define QSYNTH_CHORUS_DEFAULT_LEVEL    2.0
00042| #define QSYNTH_CHORUS_DEFAULT_SPEED    0.3
00043| #define QSYNTH_CHORUS_DEFAULT_DEPTH    8.0
00044| #define QSYNTH_CHORUS_DEFAULT_TYPE     0
00045| 
00046| 
00047| //-------------------------------------------------------------------------
00048| // qsynthOptions - Prototype settings class.
00049| //
00050| 
00051| // Forward declaration.
00052| class qsynthEngine;
00053| 
00054| class qsynthOptions
00055| {
00056| public:
00057| 
00058| 	// Constructor.
00059| 	qsynthOptions();
00060| 	// Default destructor.
00061| 	~qsynthOptions();
00062| 
00063| 	// The settings object accessor.
00064| 	QSettings& settings();
00065| 
00066| 	// Explicit I/O methods.
00067| 	void loadOptions();
00068| 	void saveOptions();
00069| 
00070| 	// Command line arguments parser.
00071| 	bool parse_args(const QStringList& args);
00072| #if QT_VERSION >= QT_VERSION_CHECK(5, 2, 0)
00073| 	void show_error(const QString& msg);
00074| #else
00075| 	// Command line usage helper.
00076|  	void print_usage(const QString& arg0);
00077| #endif
00078| 
00079| 	// Default instance setup accessor.
00080| 	qsynthSetup *defaultSetup();
00081| 
00082| 	// Display options...
00083| 	QString sMessagesFont;
00084| 	bool    bMessagesLimit;
00085| 	int     iMessagesLimitLines;
00086| 	bool    bMessagesLog;
00087| 	QString sMessagesLogPath;
00088| 	bool    bQueryClose;
00089| 	bool    bKeepOnTop;
00090| 	bool    bStdoutCapture;
00091| 	bool    bOutputMeters;
00092| 	bool    bSystemTray;
00093| 	bool    bSystemTrayQueryClose;
00094| 	bool    bStartMinimized;
00095| 	int     iBaseFontSize;
00096| 	int     iKnobStyle;
00097| 	int     iKnobMotion;
00098| 
00099| 	QString sCustomColorTheme;
00100| 	QString sCustomStyleTheme;
00101| 
00102| 	// Default options...
00103| 	QString sSoundFontDir;
00104| 	bool    bPresetPreview;
00105| 
00106| 	// Available custom engines list.
00107| 	QStringList engines;
00108| 
00109| 	// Language choices
00110| 	QString sLanguage;
00111| 
00112| 	// Engine management methods.
00113| 	void newEngine(qsynthEngine *pEngine);
00114| 	bool renameEngine(qsynthEngine *pEngine);
00115| 	void deleteEngine(qsynthEngine *pEngine);
00116| 
00117| 	// Setup registry methods.
00118| 	void loadSetup(qsynthSetup *pSetup, const QString& sName);
00119| 	void saveSetup(qsynthSetup *pSetup, const QString& sName);
00120| 
00121| 	// Preset management methods.
00122| 	bool loadPreset(qsynthEngine *pEngine, const QString& sPreset);
00123| 	bool savePreset(qsynthEngine *pEngine, const QString& sPreset);
00124| 	bool deletePreset(qsynthEngine *pEngine, const QString& sPreset);
00125| 
00126| 	// Combo box history persistence helper prototypes.
00127| 	void loadComboBoxHistory(QComboBox *pComboBox, int iLimit = 8);
00128| 	void saveComboBoxHistory(QComboBox *pComboBox, int iLimit = 8);
00129| 
00130| 	// Widget geometry persistence helper prototypes.
00131| 	void saveWidgetGeometry(QWidget *pWidget, bool bVisible = false);
00132| 	void loadWidgetGeometry(QWidget *pWidget, bool bVisible = false);
00133| 
00134| private:
00135| 
00136| 	// Settings member variables.
00137| 	QSettings m_settings;
00138| 	
00139| 	// The default setup descriptor.
00140| 	qsynthSetup *m_pDefaultSetup;
00141| };
00142| 
00143| 
00144| #endif  // __qsynthOptions_h
00145| 
00146| 
00147| // end of qsynthOptions.h
00148| 
00149| 

(End of file - total 149 lines)
</file>
```
```

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/src/qsynthOptions.cpp"
}
```
**Output:**
```
<file>
00001| // qsynthOptions.cpp
00002| //
00003| /****************************************************************************
00004|    Copyright (C) 2003-2025, rncbc aka Rui Nuno Capela. All rights reserved.
00005| 
00006|    This program is free software; you can redistribute it and/or
00007|    modify it under the terms of the GNU General Public License
00008|    as published by the Free Software Foundation; either version 2
00009|    of the License, or (at your option) any later version.
00010| 
00011|    This program is distributed in the hope that it will be useful,
00012|    but WITHOUT ANY WARRANTY; without even the implied warranty of
00013|    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
00014|    GNU General Public License for more details.
00015| 
00016|    You should have received a copy of the GNU General Public License along
00017|    with this program; if not, write to the Free Software Foundation, Inc.,
00018|    51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
00019| 
00020| *****************************************************************************/
00021| 
00022| #include "qsynthAbout.h"
00023| #include "qsynthOptions.h"
00024| 
00025| #include "qsynthEngine.h"
00026| 
00027| #include <QTextStream>
00028| #include <QComboBox>
00029| 
00030| #if QT_VERSION >= QT_VERSION_CHECK(5, 2, 0)
00031| #include <QCommandLineParser>
00032| #include <QCommandLineOption>
00033| #if defined(Q_OS_WINDOWS)
00034| #include <QMessageBox>
00035| #endif
00036| #endif
00037| 
00038| #include <QApplication>
00039| 
00040| #if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
00041| #include <QDesktopWidget>
00042| #endif
00043| 
00044| 
00045| //-------------------------------------------------------------------------
00046| // qsynthOptions - Prototype settings structure.
00047| //
00048| 
00049| // Constructor.
00050| qsynthOptions::qsynthOptions (void)
00051| 	: m_settings(QSYNTH_DOMAIN, QSYNTH_TITLE)
00052| {
00053| 	// Create default setup descriptor.
00054| 	m_pDefaultSetup = new qsynthSetup();
00055| 	// Load previous/default fluidsynth settings...
00056| 	loadSetup(m_pDefaultSetup, QString());
00057| 
00058| 	loadOptions();
00059| }
00060| 
00061| 
00062| // Default Destructor.
00063| qsynthOptions::~qsynthOptions (void)
00064| {
00065| 	saveOptions();
00066| 
00067| 	// Delete default setup descriptor.
00068| 	delete m_pDefaultSetup;
00069| 	m_pDefaultSetup = nullptr;
00070| }
00071| 
00072| 
00073| 
00074| 
00075| // Explicit load method.
00076| void qsynthOptions::loadOptions (void)
00077| {
00078| 	// Load defaults...
00079| 	m_settings.beginGroup("/Defaults");
00080| 	sSoundFontDir  = m_settings.value("/SoundFontDir").toString();
00081| 	bPresetPreview = m_settings.value("/PresetPreview", false).toBool();
00082| 	m_settings.endGroup();
00083| 
00084| 	// Load display options...
00085| 	m_settings.beginGroup("/Options");
00086| 	sMessagesFont   = m_settings.value("/MessagesFont").toString();
00087| 	bMessagesLimit  = m_settings.value("/MessagesLimit", true).toBool();
00088| 	iMessagesLimitLines = m_settings.value("/MessagesLimitLines", 1000).toInt();
00089| 	bMessagesLog    = m_settings.value("/MessagesLog", false).toBool();
00090| 	sMessagesLogPath = m_settings.value("/MessagesLogPath", "qsynth.log").toString();
00091| 	bQueryClose     = m_settings.value("/QueryClose", true).toBool();
00092| 	bKeepOnTop      = m_settings.value("/KeepOnTop", false).toBool();
00093| 	bStdoutCapture  = m_settings.value("/StdoutCapture", true).toBool();
00094| 	bOutputMeters   = m_settings.value("/OutputMeters", false).toBool();
00095| 	bSystemTray     = m_settings.value("/SystemTray", false).toBool();
00096| 	bSystemTrayQueryClose = m_settings.value("/SystemTrayQueryClose", true).toBool();
00097| 	bStartMinimized = m_settings.value("/StartMinimized", false).toBool();
00098| 	iBaseFontSize   = m_settings.value("/BaseFontSize", 0).toInt();
00099| 	iKnobStyle      = m_settings.value("/KnobStyle", 0).toInt();
00100| 	iKnobMotion     = m_settings.value("/KnobMotion", 1).toInt();
00101| 	m_settings.endGroup();
00102| 
00103| 	// Load custom options...
00104| 	m_settings.beginGroup("/Custom");
00105| 	sCustomColorTheme = m_settings.value("/ColorTheme").toString();
00106| 	sCustomStyleTheme = m_settings.value("/StyleTheme").toString();
00107| 	sLanguage = m_settings.value("/Language").toString();
00108| 	m_settings.endGroup();
00109| 
00110| 	// Load custom additional engines.
00111| 	m_settings.beginGroup("/Engines");
00112| 	const QString sEnginePrefix = "/Engine%1";
00113| 	int iEngine = 0;
00114| 	for (;;) {
00115| 		QString sItem = m_settings.value(sEnginePrefix.arg(++iEngine)).toString();
00116| 		if (sItem.isEmpty())
00117| 			break;
00118| 		engines.append(sItem);
00119| 	}
00120| 	m_settings.endGroup();
00121| }
00122| 
00123| 
00124| // Explicit save method.
00125| void qsynthOptions::saveOptions (void)
00126| {
00127| 	// Make program version available in the future.
00128| 	m_settings.beginGroup("/Program");
00129| 	m_settings.setValue("/Version", PROJECT_VERSION);
00130| 	m_settings.endGroup();
00131| 
00132| 	// Save defaults...
00133| 	m_settings.beginGroup("/Defaults");
00134| 	m_settings.setValue("/SoundFontDir", sSoundFontDir);
00135| 	m_settings.setValue("/PresetPreview", bPresetPreview);
00136| 	m_settings.endGroup();
00137| 
00138| 	// Save display options...
00139| 	m_settings.beginGroup("/Options");
00140| 	m_settings.setValue("/MessagesFont", sMessagesFont);
00141| 	m_settings.setValue("/MessagesLimit", bMessagesLimit);
00142| 	m_settings.setValue("/MessagesLimitLines", iMessagesLimitLines);
00143| 	m_settings.setValue("/MessagesLog", bMessagesLog);
00144| 	m_settings.setValue("/MessagesLogPath", sMessagesLogPath);
00145| 	m_settings.setValue("/QueryClose", bQueryClose);
00146| 	m_settings.setValue("/KeepOnTop", bKeepOnTop);
00147| 	m_settings.setValue("/StdoutCapture", bStdoutCapture);
00148| 	m_settings.setValue("/OutputMeters", bOutputMeters);
00149| 	m_settings.setValue("/SystemTray", bSystemTray);
00150| 	m_settings.setValue("/SystemTrayQueryClose", bSystemTrayQueryClose);
00151| 	m_settings.setValue("/StartMinimized", bStartMinimized);
00152| 	m_settings.setValue("/BaseFontSize", iBaseFontSize);
00153| 	m_settings.setValue("/KnobStyle", iKnobStyle);
00154| 	m_settings.setValue("/KnobMotion", iKnobMotion);
00155| 	m_settings.endGroup();
00156| 
00157| 	// Save custom options...
00158| 	m_settings.beginGroup("/Custom");
00159| 	m_settings.setValue("/ColorTheme", sCustomColorTheme);
00160| 	m_settings.setValue("/StyleTheme", sCustomStyleTheme);
00161| 	m_settings.setValue("/Language", sLanguage);
00162| 	m_settings.endGroup();
00163| 
00164| 	// Save engines list...
00165| 	m_settings.beginGroup("/Engines");
00166| 	// Save last preset list.
00167| 	const QString sEnginePrefix = "/Engine%1";
00168| 	int iEngine = 0;
00169| 	QStringListIterator iter(engines);
00170| 	while (iter.hasNext())
00171| 		m_settings.setValue(sEnginePrefix.arg(++iEngine), iter.next());
00172| 	// Cleanup old entries, if any...
00173| 	while (!m_settings.value(sEnginePrefix.arg(++iEngine)).toString().isEmpty())
00174| 		m_settings.remove(sEnginePrefix.arg(iEngine));
00175| 	m_settings.endGroup();
00176| 
00177| 	// Save/commit to disk.
00178| 	m_settings.sync();
00179| }
00180| 
00181| 
00182| // Default instance setup accessor.
00183| qsynthSetup *qsynthOptions::defaultSetup (void)
00184| {
00185| 	return m_pDefaultSetup;
00186| }
00187| 
00188| 
00189| //-------------------------------------------------------------------------
00190| // Settings accessor.
00191| //
00192| 
00193| QSettings& qsynthOptions::settings (void)
00194| {
00195| 	return m_settings;
00196| }
00197| 
00198| 
00199| //-------------------------------------------------------------------------
00200| // Command-line argument stuff. Mostly to mimic fluidsynth CLI.
00201| //
00202| 
00203| #if QT_VERSION >= QT_VERSION_CHECK(5, 2, 0)
00204| 
00205| void qsynthOptions::show_error( const QString& msg )
00206| {
00207| #if defined(Q_OS_WINDOWS)
00208| 	QMessageBox::information(nullptr, QApplication::applicationName(), msg);
00209| #else
00210| 	const QByteArray tmp = msg.toUtf8() + '\n';
00211| 	::fputs(tmp.constData(), stderr);
00212| #endif
00213| }
00214| 
00215| #else
00216| 
00217| // Help about command line options.
00218| void qsynthOptions::print_usage ( const QString& arg0 )
00219| {
00220| 	QTextStream out(stderr);
00221| 	const QString sEot = "\n\t";
00222| 	const QString sEol = "\n\n";
00223| 
00224| 	out << QObject::tr("Usage: %1"
00225| 		" [options] [soundfonts] [midifiles]").arg(arg0) + sEol;
00226| 	out << QSYNTH_TITLE " - " + QObject::tr(QSYNTH_SUBTITLE) + sEol;
00227| 	out << QObject::tr("Options") + ":" + sEol;
00228| 	out << "  -n, --no-midi-in" + sEot +
00229| 		QObject::tr("Don't create a midi driver to read MIDI input events [default = yes]") + sEol;
00230| 	out << "  -m, --midi-driver=[label]" + sEot +
00231| 		QObject::tr("The name of the midi driver to use [oss,alsa,alsa_seq,...]") + sEol;
00232| 	out << "  -K, --midi-channels=[num]" + sEot +
00233| 		QObject::tr("The number of midi channels [default = 16]") + sEol;
00234| 	out << "  -a, --audio-driver=[label]" + sEot +
00235| 		QObject::tr("The audio driver [alsa,jack,oss,dsound,...]") + sEol;
00236| 	out << "  -j, --connect-jack-outputs" + sEot +
00237| 		QObject::tr("Attempt to connect the jack outputs to the physical ports") + sEol;
00238| 	out << "  -L, --audio-channels=[num]" + sEot +
00239| 		QObject::tr("The number of stereo audio channels [default = 1]") + sEol;
00240| 	out << "  -G, --audio-groups=[num]" + sEot +
00241| 		QObject::tr("The number of audio groups [default = 1]") + sEol;
00242| 	out << "  -z, --audio-bufsize=[size]" + sEot +
00243| 		QObject::tr("Size of each audio buffer") + sEol;
00244| 	out << "  -c, --audio-bufcount=[count]" + sEot +
00245| 		QObject::tr("Number of audio buffers") + sEol;
00246| 	out << "  -r, --sample-rate=[rate]" + sEot +
00247| 		QObject::tr("Set the sample rate") + sEol;
00248| 	out << "  -R, --reverb=[flag]" + sEot +
00249| 		QObject::tr("Turn the reverb on or off [1|0|yes|no|on|off, default = on]") + sEol;
00250| 	out << "  -C, --chorus=[flag]" + sEot +
00251| 		QObject::tr("Turn the chorus on or off [1|0|yes|no|on|off, default = on]") + sEol;
00252| 	out << "  -g, --gain=[gain]" + sEot +
00253| 		QObject::tr("Set the master gain [0 < gain < 2, default = 1]") + sEol;
00254| 	out << "  -o, --option [name=value]" + sEot +
00255| 		QObject::tr("Define a setting name=value") + sEol;
00256| 	out << "  -s, --server" + sEot +
00257| 		QObject::tr("Create and start server [default = no]") + sEol;
00258| 	out << "  -i, --no-shell" + sEot +
00259| 		QObject::tr("Don't read commands from the shell [ignored]") + sEol;
00260| 	out << "  -d, --dump" + sEot +
00261| 		QObject::tr("Dump midi router events") + sEol;
00262| 	out << "  -V, --verbose" + sEot +
00263| 		QObject::tr("Print out verbose messages about midi events") + sEol;
00264| 	out << "  -h, --help" + sEot +
00265| 		QObject::tr("Show help about command line options") + sEol;
00266| 	out << "  -v, --version" + sEot +
00267| 		QObject::tr("Show version information") + sEol;
00268| }
00269| 
00270| #endif
00271| 
00272| 
00273| // Parse command line arguments into fluidsynth settings.
00274| bool qsynthOptions::parse_args ( const QStringList& args )
00275| {
00276| 	int iSoundFontOverride = 0;
00277| 
00278| #if QT_VERSION >= QT_VERSION_CHECK(5, 2, 0)
00279| 
00280| 	QCommandLineParser parser;
00281| 	parser.setApplicationDescription(
00282| 		QSYNTH_TITLE " - " + QObject::tr(QSYNTH_SUBTITLE));
00283| 
00284| 	parser.addOption({{"n", "no-midi-in"},
00285| 		QObject::tr("Don't create a midi driver to read MIDI input events [default = yes]")});
00286| 	parser.addOption({{"m", "midi-driver"},
00287| 		QObject::tr("The name of the midi driver to use [oss,alsa,alsa_seq,...]"), "label"});
00288| 	parser.addOption({{"K", "midi-channels"},
00289| 		QObject::tr("The number of midi channels [default = 16]"), "num"});
00290| 	parser.addOption({{"a", "audio-driver"},
00291| 		QObject::tr("The audio driver [alsa,jack,oss,dsound,...]"), "label"});
00292| 	parser.addOption({{"j", "connect-jack-outputs"},
00293| 		QObject::tr("Attempt to connect the jack outputs to the physical ports")});
00294| 	parser.addOption({{"L", "audio-channels"},
00295| 		QObject::tr("The number of stereo audio channels [default = 1]"), "num"});
00296| 	parser.addOption({{"G", "audio-groups"},
00297| 		QObject::tr("The number of audio groups [default = 1]"), "num"});
00298| 	parser.addOption({{"z", "audio-bufsize"},
00299| 		QObject::tr("Size of each audio buffer"), "size"});
00300| 	parser.addOption({{"c", "audio-bufcount"},
00301| 		QObject::tr("Number of audio buffers"), "count"});
00302| 	parser.addOption({{"r", "sample-rate"},
00303| 		QObject::tr("Set the sample rate"), "rate"});
00304| 	parser.addOption({{"R", "reverb"},
00305| 		QObject::tr("Turn the reverb on or off [1|0|yes|no|on|off, default = on]"), "flag"});
00306| 	parser.addOption({{"C", "chorus"},
00307| 		QObject::tr("Turn the chorus on or off [1|0|yes|no|on|off, default = on]"), "flag"});
00308| 	parser.addOption({{"g", "gain"},
00309| 		QObject::tr("Set the master gain [0 < gain < 10, default = 1]"), "gain"});
00310| 	parser.addOption({{"o", "option"},
00311| 		QObject::tr("Define a setting name=value"), "name=value"});
00312| 	parser.addOption({{"s", "server"},
00313| 		QObject::tr("Create and start server [default = no]")});
00314| 	parser.addOption({{"i", "no-shell"},
00315| 		QObject::tr("Don't read commands from the shell [ignored]")});
00316| 	parser.addOption({{"d", "dump"},
00317| 		QObject::tr("Dump midi router events")});
00318| 	parser.addOption({{"V", "verbose"},
00319| 		QObject::tr("Print out verbose messages about midi events")});
00320| 	const QCommandLineOption& helpOption = parser.addHelpOption();
00321| 	const QCommandLineOption& versionOption = parser.addVersionOption();
00322| 	parser.addPositionalArgument("soundfonts",
00323| 		QObject::tr("SoundFont Files"),
00324| 		QObject::tr("[soundfonts]"));
00325| 	parser.addPositionalArgument("midifiles",
00326| 		QObject::tr("MIDI Files"),
00327| 		QObject::tr("[midifiles]"));
00328| 
00329| 	if (!parser.parse(args)) {
00330| 		show_error(parser.errorText());
00331| 		return false;
00332| 	}
00333| 
00334| 	if (parser.isSet(helpOption)) {
00335| 		show_error(parser.helpText());
00336| 		return false;
00337| 	}
00338| 
00339| 	if (parser.isSet(versionOption)) {
00340| 		QString sVersion = QString("%1 %2\n")
00341| 			.arg(QSYNTH_TITLE)
00342| 			.arg(QCoreApplication::applicationVersion());
00343| 		sVersion += QString("Qt: %1").arg(qVersion());
00344| 	#if defined(QT_STATIC)
00345| 		sVersion += "-static";
00346| 	#endif
00347| 	#if QT_VERSION >= QT_VERSION_CHECK(5, 5, 0)
00348| 		sVersion += ' ';
00349| 		sVersion += '(';
00350| 		sVersion += QApplication::platformName();
00351| 		sVersion += ')';
00352| 	#endif
00353| 		sVersion += '\n';
00354| 		sVersion += QString("FluidSynth: %1\n")
00355| 			.arg(::fluid_version_str());
00356| 		show_error(sVersion);
00357| 		return false;
00358| 	}
00359| 
00360| 	if (parser.isSet("no-midi-in")) {
00361| 		m_pDefaultSetup->bMidiIn = false;
00362| 	}
00363| 
00364| 	if (parser.isSet("midi-driver")) {
00365| 		const QString& sVal = parser.value("midi-driver");
00366| 		if (sVal.isEmpty()) {
00367| 			show_error(QObject::tr("Option -m requires an argument (midi-driver)."));
00368| 			return false;
00369| 		}
00370| 		m_pDefaultSetup->sMidiDriver = sVal;
00371| 	}
00372| 
00373| 	if (parser.isSet("midi-channels")) {
00374| 		bool bOK = false;
00375| 		const int iVal = parser.value("midi-channels").toInt(&bOK);
00376| 		if (!bOK) {
00377| 			show_error(QObject::tr("Option -K requires an argument (midi-channels)."));
00378| 			return false;
00379| 		}
00380| 		m_pDefaultSetup->iMidiChannels = iVal;
00381| 	}
00382| 
00383| 	if (parser.isSet("audio-driver")) {
00384| 		const QString& sVal = parser.value("audio-driver");
00385| 		if (sVal.isEmpty()) {
00386| 			show_error(QObject::tr("Option -a requires an argument (audio-driver)."));
00387| 			return false;
00388| 		}
00389| 		m_pDefaultSetup->sAudioDriver = sVal;
00390| 	}
00391| 
00392| 	if (parser.isSet("connect-jack-outputs")) {
00393| 		m_pDefaultSetup->bJackAutoConnect = true;
00394| 	}
00395| 
00396| 	if (parser.isSet("audio-channels")) {
00397| 		bool bOK = false;
00398| 		const int iVal = parser.value("audio-channels").toInt(&bOK);
00399| 		if (!bOK) {
00400| 			show_error(QObject::tr("Option -L requires an argument (audio-channels)."));
00401| 			return false;
00402| 		}
00403| 		m_pDefaultSetup->iAudioChannels = iVal;
00404| 	}
00405| 
00406| 	if (parser.isSet("audio-groups")) {
00407| 		bool bOK = false;
00408| 		const int iVal = parser.value("audio-groups").toInt(&bOK);
00409| 		if (!bOK) {
00410| 			show_error(QObject::tr("Option -G requires an argument (audio-groups)."));
00411| 			return false;
00412| 		}
00413| 		m_pDefaultSetup->iAudioGroups = iVal;
00414| 	}
00415| 
00416| 	if (parser.isSet("audio-bufsize")) {
00417| 		bool bOK = false;
00418| 		const int iVal = parser.value("audio-bufsize").toInt(&bOK);
00419| 		if (!bOK) {
00420| 			show_error(QObject::tr("Option -z requires an argument (audio-bufsize)."));
00421| 			return false;
00422| 		}
00423| 		m_pDefaultSetup->iAudioBufSize =iVal;
00424| 	}
00425| 
00426| 	if (parser.isSet("audio-bufcount")) {
00427| 		bool bOK = false;
00428| 		const int iVal = parser.value("audio-bufcount").toInt(&bOK);
00429| 		if (!bOK) {
00430| 			show_error(QObject::tr("Option -c requires an argument (audio-bufcount)."));
00431| 			return false;
00432| 		}
00433| 		m_pDefaultSetup->iAudioBufCount = iVal;
00434| 	}
00435| 
00436| 	if (parser.isSet("sample-rate")) {
00437| 		bool bOK = false;
00438| 		const float fVal = parser.value("sample-rate").toFloat(&bOK);
00439| 		if (!bOK) {
00440| 			show_error(QObject::tr("Option -r requires an argument (sample-rate)."));
00441| 			return false;
00442| 		}
00443| 		m_pDefaultSetup->fSampleRate = fVal;
00444| 	}
00445| 
00446| 	if (parser.isSet("reverb")) {
00447| 		const QString& sVal = parser.value("reverb");
00448| 		if (sVal.isEmpty()) {
00449| 			m_pDefaultSetup->bReverbActive = true;
00450| 		} else {
00451| 			m_pDefaultSetup->bReverbActive = !(sVal == "0" || sVal == "no" || sVal == "off");
00452| 		}
00453| 	}
00454| 
00455| 	if (parser.isSet("chorus")) {
00456| 		const QString& sVal = parser.value("chorus");
00457| 		if (sVal.isEmpty()) {
00458| 			m_pDefaultSetup->bChorusActive = true;
00459| 		} else {
00460| 			m_pDefaultSetup->bChorusActive = !(sVal == "0" || sVal == "no" || sVal == "off");
00461| 		}
00462| 	}
00463| 
00464| 	if (parser.isSet("gain")) {
00465| 		bool bOK = false;
00466| 		const float fVal = parser.value("gain").toFloat(&bOK);
00467| 		if (!bOK) {
00468| 			show_error(QObject::tr("Option -g requires an argument (gain)."));
00469| 			return false;
00470| 		}
00471| 		m_pDefaultSetup->fGain = fVal;
00472| 	}
00473| 
00474| 	if (parser.isSet("option")) {
00475| 		const QStringList& sValues = parser.values("option");
00476| 		if (sValues.isEmpty()) {
00477| 			show_error(QObject::tr("Option -o requires an argument."));
00478| 			return false;
00479| 		}
00480| 		m_pDefaultSetup->options.append(sValues);
00481| 	}
00482| 
00483| 	if (parser.isSet("server")) {
00484| 		m_pDefaultSetup->bServer = true;
00485| 	}
00486| 
00487| 	if (parser.isSet("no-shell")) {
00488| 		// Just ignore this one...
00489| 	}
00490| 
00491| 	if (parser.isSet("dump")) {
00492| 		m_pDefaultSetup->bMidiDump = true;
00493| 	}
00494| 
00495| 	if (parser.isSet("verbose")) {
00496| 		m_pDefaultSetup->bVerbose = true;
00497| 	}
00498| 
00499| 	foreach(const QString& sArg, parser.positionalArguments()) {
00500| 		const QByteArray tmp = sArg.toUtf8();
00501| 		const char *name = tmp.constData();
00502| 		if (::fluid_is_soundfont(name)) {
00503| 			if (++iSoundFontOverride == 1) {
00504| 				m_pDefaultSetup->soundfonts.clear();
00505| 				m_pDefaultSetup->bankoffsets.clear();
00506| 			}
00507| 			m_pDefaultSetup->soundfonts.append(name);
00508| 			m_pDefaultSetup->bankoffsets.append(QString());
00509| 		} else if (::fluid_is_midifile(name)) {
00510| 			m_pDefaultSetup->midifiles.append(name);
00511| 		} else {
00512| 			show_error(QObject::tr("Unknown option '%1'.").arg(name));
00513| 			return false;
00514| 		}
00515| 	}
00516| 
00517| #else
00518| 
00519| 	QTextStream out(stderr);
00520| 	const QString sEol = "\n\n";
00521| 	const int argc = args.count();
00522| 
00523| 	for (int i = 1; i < argc; ++i) {
00524| 
00525| 		QString sVal;
00526| 		QString sArg = args.at(i);
00527| 		const int iEqual = sArg.indexOf('=');
00528| 		if (iEqual >= 0) {
00529| 			sVal = sArg.right(sArg.length() - iEqual - 1);
00530| 			sArg = sArg.left(iEqual);
00531| 		}
00532| 		else if (i < argc - 1) {
00533| 			sVal = args.at(i + 1);
00534| 			if (sVal[0] == '-')
00535| 				sVal.clear();
00536| 		}
00537| 
00538| 		if (sArg == "-n" || sArg == "--no-midi-in") {
00539| 			m_pDefaultSetup->bMidiIn = false;
00540| 		}
00541| 		else if (sArg == "-m" || sArg == "--midi-driver") {
00542| 			if (sVal.isEmpty()) {
00543| 				out << QObject::tr("Option -m requires an argument (midi-driver).") + sEol;
00544| 				return false;
00545| 			}
00546| 			m_pDefaultSetup->sMidiDriver = sVal;
00547| 			if (iEqual < 0)
00548| 				++i;
00549| 		}
00550| 		else if (sArg == "-K" || sArg == "--midi-channels") {
00551| 			if (sVal.isEmpty()) {
00552| 				out << QObject::tr("Option -K requires an argument (midi-channels).") + sEol;
00553| 				return false;
00554| 			}
00555| 			m_pDefaultSetup->iMidiChannels = sVal.toInt();
00556| 			if (iEqual < 0)
00557| 				++i;
00558| 		}
00559| 		else if (sArg == "-a" || sArg == "--audio-driver") {
00560| 			if (sVal.isEmpty()) {
00561| 				out << QObject::tr("Option -a requires an argument (audio-driver).") + sEol;
00562| 				return false;
00563| 			}
00564| 			m_pDefaultSetup->sAudioDriver = sVal;
00565| 			if (iEqual < 0)
00566| 				++i;
00567| 		}
00568| 		else if (sArg == "-j" || sArg == "--connect-jack-outputs") {
00569| 			m_pDefaultSetup->bJackAutoConnect = true;
00570| 		}
00571| 		else if (sArg == "-L" || sArg == "--audio-channels") {
00572| 			if (sVal.isEmpty()) {
00573| 				out << QObject::tr("Option -L requires an argument (audio-channels).") + sEol;
00574| 				return false;
00575| 			}
00576| 			m_pDefaultSetup->iAudioChannels = sVal.toInt();
00577| 			if (iEqual < 0)
00578| 				++i;
00579| 		}
00580| 		else if (sArg == "-G" || sArg == "--audio-groups") {
00581| 			if (sVal.isEmpty()) {
00582| 				out << QObject::tr("Option -G requires an argument (audio-groups).") + sEol;
00583| 				return false;
00584| 			}
00585| 			m_pDefaultSetup->iAudioGroups = sVal.toInt();
00586| 			if (iEqual < 0)
00587| 				i++;
00588| 		}
00589| 		else if (sArg == "-z" || sArg == "--audio-bufsize") {
00590| 			if (sVal.isEmpty()) {
00591| 				out << QObject::tr("Option -z requires an argument (audio-bufsize).") + sEol;
00592| 				return false;
00593| 			}
00594| 			m_pDefaultSetup->iAudioBufSize = sVal.toInt();
00595| 			if (iEqual < 0)
00596| 				++i;
00597| 		}
00598| 		else if (sArg == "-c" || sArg == "--audio-bufcount") {
00599| 			if (sVal.isEmpty()) {
00600| 				out << QObject::tr("Option -c requires an argument (audio-bufcount).") + sEol;
00601| 				return false;
00602| 			}
00603| 			m_pDefaultSetup->iAudioBufCount = sVal.toInt();
00604| 			if (iEqual < 0)
00605| 				++i;
00606| 		}
00607| 		else if (sArg == "-r" || sArg == "--sample-rate") {
00608| 			if (sVal.isEmpty()) {
00609| 				out << QObject::tr("Option -r requires an argument (sample-rate).") + sEol;
00610| 				return false;
00611| 			}
00612| 			m_pDefaultSetup->fSampleRate = sVal.toFloat();
00613| 			if (iEqual < 0)
00614| 				++i;
00615| 		}
00616| 		else if (sArg == "-R" || sArg == "--reverb") {
00617| 			if (sVal.isEmpty()) {
00618| 				m_pDefaultSetup->bReverbActive = true;
00619| 			} else {
00620| 				m_pDefaultSetup->bReverbActive = !(sVal == "0" || sVal == "no" || sVal == "off");
00621| 				if (iEqual < 0)
00622| 					++i;
00623| 			}
00624| 		}
00625| 		else if (sArg == "-C" || sArg == "--chorus") {
00626| 			if (sVal.isEmpty()) {
00627| 				m_pDefaultSetup->bChorusActive = true;
00628| 			} else {
00629| 				m_pDefaultSetup->bChorusActive = !(sVal == "0" || sVal == "no" || sVal == "off");
00630| 				if (iEqual < 0)
00631| 					++i;
00632| 			}
00633| 		}
00634| 		else if (sArg == "-g" || sArg == "--gain") {
00635| 			if (sVal.isEmpty()) {
00636| 				out << QObject::tr("Option -g requires an argument (gain).") + sEol;
00637| 				return false;
00638| 			}
00639| 			m_pDefaultSetup->fGain = sVal.toFloat();
00640| 			if (iEqual < 0)
00641| 				++i;
00642| 		}
00643| 		else if (sArg == "-o" || sArg == "--option") {
00644| 			if (++i >= argc) {
00645| 				out << QObject::tr("Option -o requires an argument.") + sEol;
00646| 				return false;
00647| 			}
00648| 			m_pDefaultSetup->options.append(args.at(i));
00649| 		}
00650| 		else if (sArg == "-s" || sArg == "--server") {
00651| 			m_pDefaultSetup->bServer = true;
00652| 		}
00653| 		else if (sArg == "-i" || sArg == "--no-shell") {
00654| 			// Just ignore this one...
00655| 		}
00656| 		else if (sArg == "-d" || sArg == "--dump") {
00657| 			m_pDefaultSetup->bMidiDump = true;
00658| 		}
00659| 		else if (sArg == "-V" || sArg == "--verbose") {
00660| 			m_pDefaultSetup->bVerbose = true;
00661| 		}
00662| 		else if (sArg == "-h" || sArg == "--help") {
00663| 			print_usage(args.at(0));
00664| 			return false;
00665| 		}
00666| 		else if (sArg == "-v" || sArg == "--version") {
00667| 			out << QString("%1: %2\n")
00668| 				.arg(QSYNTH_TITLE)
00669| 				.arg(QCoreApplication::applicationVersion()));
00670| 			out << QString("Qt: %1").arg(qVersion());
00671| 		#if defined(QT_STATIC)
00672| 			out << "-static";
00673| 		#endif
00674| 			out << '\n';
00675| 			out << QString("FluidSynth: %1\n")
00676| 				.arg(::fluid_version_str());
00677| 			return false;
00678| 		}
00679| 		else {
00680| 			const QByteArray tmp = args.at(i).toUtf8();
00681| 			const char *name = tmp.constData();
00682| 			if (::fluid_is_soundfont(name)) {
00683| 				if (++iSoundFontOverride == 1) {
00684| 					m_pDefaultSetup->soundfonts.clear();
00685| 					m_pDefaultSetup->bankoffsets.clear();
00686| 				}
00687| 				m_pDefaultSetup->soundfonts.append(name);
00688| 				m_pDefaultSetup->bankoffsets.append(QString());
00689| 			}
00690| 			else if (::fluid_is_midifile(name)) {
00691| 				m_pDefaultSetup->midifiles.append(name);
00692| 			}
00693| 			else {
00694| 				out << QObject::tr("Unknown option '%1'.").arg(name) + sEol;
00695| 				print_usage(args.at(0));
00696| 				return false;
00697| 			}
00698| 		}
00699| 	}
00700| 
00701| #endif
00702| 
00703| 	// Alright with argument parsing.
00704| 	return true;
00705| }
00706| 
00707| 
00708| //---------------------------------------------------------------------------
00709| // Engine entry management methods.
00710| 
00711| void qsynthOptions::newEngine ( qsynthEngine *pEngine )
00712| {
00713| 	if (pEngine == nullptr)
00714| 		return;
00715| 	if (pEngine->isDefault())
00716| 		return;
00717| 
00718| 	const QString& sName = pEngine->name();
00719| 	if (!engines.contains(sName))
00720| 		engines.append(sName);
00721| }
00722| 
00723| 
00724| bool qsynthOptions::renameEngine ( qsynthEngine *pEngine )
00725| {
00726| 	if (pEngine == nullptr)
00727| 		return false;
00728| 
00729| 	qsynthSetup *pSetup = pEngine->setup();
00730| 	if (pSetup == nullptr)
00731| 		return false;
00732| 
00733| 	const QString sOldName = pEngine->name();
00734| 	const QString sNewName = pSetup->sDisplayName;
00735| 	if (sOldName == sNewName)
00736| 		return false;
00737| 
00738| 	pEngine->setName(sNewName);
00739| 
00740| 	if (!pEngine->isDefault()) {
00741| 		engines = engines.replaceInStrings(sOldName, sNewName);
00742| 		m_settings.remove("/Engine/" + sOldName);
00743| 	}
00744| 
00745| 	return true;
00746| }
00747| 
00748| 
00749| void qsynthOptions::deleteEngine ( qsynthEngine *pEngine )
00750| {
00751| 	if (pEngine == nullptr)
00752| 		return;
00753| 	if (pEngine->isDefault())
00754| 		return;
00755| 
00756| 	const QString& sName = pEngine->name();
00757| 	int iEngine = engines.indexOf(sName);
00758| 	if (iEngine >= 0)
00759| 		engines.removeAt(iEngine);
00760| 
00761| 	m_settings.remove("/Engine/" + sName);
00762| }
00763| 
00764| 
00765| //---------------------------------------------------------------------------
00766| // Setup registry methods.
00767| 
00768| // Load instance m_settings.
00769| void qsynthOptions::loadSetup ( qsynthSetup *pSetup, const QString& sName )
00770| {
00771| 	if (pSetup == nullptr)
00772| 		return;
00773| 
00774| 	// Begin at key group?
00775| 	if (!sName.isEmpty())
00776| 		m_settings.beginGroup("/Engine/" + sName);
00777| 
00778| 	// Shall we have a default display name.
00779| 	QString sDisplayName = sName;
00780| 	if (sDisplayName.isEmpty())
00781| 		sDisplayName = QSYNTH_TITLE "1";
00782| 
00783| 	// Load previous/default fluidsynth m_settings...
00784| 	m_settings.beginGroup("/Settings");
00785| 	pSetup->sDisplayName     = m_settings.value("/DisplayName", sDisplayName).toString();
00786| 	pSetup->bMidiIn          = m_settings.value("/MidiIn", true).toBool();
00787| #if defined(Q_OS_MACOS)
00788| 	pSetup->sMidiDriver      = m_settings.value("/MidiDriver", "coremidi").toString();
00789| 	pSetup->sAudioDriver     = m_settings.value("/AudioDriver", "coreaudio").toString();
00790| #elif defined(Q_OS_WINDOWS)
00791| 	pSetup->sMidiDriver      = m_settings.value("/MidiDriver", "winmidi").toString();
00792| 	pSetup->sAudioDriver     = m_settings.value("/AudioDriver", "dsound").toString();
00793| #elif defined(Q_OS_OPENBSD)
00794| 	pSetup->sMidiDriver      = m_settings.value("/MidiDriver", "sndio").toString();
00795| 	pSetup->sAudioDriver     = m_settings.value("/AudioDriver", "sndio").toString();
00796| #else
00797| 	pSetup->sMidiDriver      = m_settings.value("/MidiDriver", "alsa_seq").toString();
00798| 	pSetup->sAudioDriver     = m_settings.value("/AudioDriver", "jack").toString();
00799| #endif
00800| #if defined(Q_OS_WINDOWS)
00801| 	pSetup->iAudioBufSize    = m_settings.value("/AudioBufSize", 512).toInt();
00802| 	pSetup->iAudioBufCount   = m_settings.value("/AudioBufCount", 8).toInt();
00803| #else
00804| 	pSetup->iAudioBufSize    = m_settings.value("/AudioBufSize", 64).toInt();
00805| 	pSetup->iAudioBufCount   = m_settings.value("/AudioBufCount", 2).toInt();
00806| #endif
00807| 	pSetup->sMidiName        = m_settings.value("/AlsaName", "pid").toString();
00808| 	pSetup->bMidiAutoConnect = m_settings.value("/MidiAutoConnect", true).toBool();
00809| 	pSetup->sJackName        = m_settings.value("/JackName", "qsynth").toString();
00810| 	pSetup->bJackAutoConnect = m_settings.value("/JackAutoConnect", true).toBool();
00811| 	pSetup->bJackMulti       = m_settings.value("/JackMulti", false).toBool();
00812| 	pSetup->bWasapiExclusive = m_settings.value("/WasapiExclusive", false).toBool();
00813| #if defined(Q_OS_OPENBSD)
00814| 	pSetup->sMidiDevice      = m_settings.value("/MidiDevice", "midithru/0").toString();
00815| #else
00816| 	pSetup->sMidiDevice      = m_settings.value("/MidiDevice").toString();
00817| #endif
00818| 	pSetup->iMidiChannels    = m_settings.value("/MidiChannels", 16).toInt();
00819| 	pSetup->sMidiBankSelect  = m_settings.value("/MidiBankSelect", "gm").toString();
00820| 	pSetup->sAudioDevice     = m_settings.value("/AudioDevice").toString();
00821| 	pSetup->iAudioChannels   = m_settings.value("/AudioChannels", 1).toInt();
00822| 	pSetup->iAudioGroups     = m_settings.value("/AudioGroups", 1).toInt();
00823| 	pSetup->sSampleFormat    = m_settings.value("/SampleFormat", "16bits").toString();
00824| 	pSetup->fSampleRate      = m_settings.value("/SampleRate", 44100.0).toDouble();
00825| 	pSetup->iPolyphony       = m_settings.value("/Polyphony", 256).toInt();
00826| 	pSetup->bReverbActive    = m_settings.value("/ReverbActive", true).toBool();
00827| 	pSetup->fReverbRoom      = m_settings.value("/ReverbRoom",  QSYNTH_REVERB_DEFAULT_ROOMSIZE).toDouble();
00828| 	pSetup->fReverbDamp      = m_settings.value("/ReverbDamp",  QSYNTH_REVERB_DEFAULT_DAMP).toDouble();
00829| 	pSetup->fReverbWidth     = m_settings.value("/ReverbWidth", QSYNTH_REVERB_DEFAULT_WIDTH).toDouble();
00830| 	pSetup->fReverbLevel     = m_settings.value("/ReverbLevel", QSYNTH_REVERB_DEFAULT_LEVEL).toDouble();
00831| 	pSetup->bChorusActive    = m_settings.value("/ChorusActive", true).toBool();
00832| 	pSetup->iChorusNr        = m_settings.value("/ChorusNr",    QSYNTH_CHORUS_DEFAULT_N).toInt();
00833| 	pSetup->fChorusLevel     = m_settings.value("/ChorusLevel", QSYNTH_CHORUS_DEFAULT_LEVEL).toDouble();
00834| 	pSetup->fChorusSpeed     = m_settings.value("/ChorusSpeed", QSYNTH_CHORUS_DEFAULT_SPEED).toDouble();
00835| 	pSetup->fChorusDepth     = m_settings.value("/ChorusDepth", QSYNTH_CHORUS_DEFAULT_DEPTH).toDouble();
00836| 	pSetup->iChorusType      = m_settings.value("/ChorusType",  QSYNTH_CHORUS_DEFAULT_TYPE).toInt();
00837| 	pSetup->bLadspaActive    = m_settings.value("/LadspaActive", false).toBool();
00838| 	pSetup->fGain            = m_settings.value("/Gain", QSYNTH_MASTER_DEFAULT_GAIN).toDouble();
00839| 	pSetup->bServer          = m_settings.value("/Server", false).toBool();
00840| 	pSetup->bMidiDump        = m_settings.value("/MidiDump", false).toBool();
00841| 	pSetup->bVerbose         = m_settings.value("/Verbose", false).toBool();
00842| 	m_settings.beginGroup("/Custom");
00843| 	QStringListIterator keys_iter(m_settings.childKeys());
00844| 	while (keys_iter.hasNext()) {
00845| 		const QString& sKey = keys_iter.next();
00846| 		const QString& sVal = m_settings.value("/" + sKey).toString();
00847| 		pSetup->settings.insert(sKey, sVal);
00848| 	}
00849| 	m_settings.endGroup();
00850| 	m_settings.endGroup();
00851| 
00852| 	// Load soundfont list...
00853| 	m_settings.beginGroup("/SoundFonts");
00854| 	const QString sSoundFontPrefix  = "/SoundFont%1";
00855| 	const QString sBankOffsetPrefix = "/BankOffset%1";
00856| 	int i = 0;
00857| 	for (;;) {
00858| 		++i;
00859| 		QString sSoundFont  = m_settings.value(sSoundFontPrefix.arg(i)).toString();
00860| 		QString sBankOffset = m_settings.value(sBankOffsetPrefix.arg(i)).toString();
00861| 		if (sSoundFont.isEmpty())
00862| 				break;
00863| 		pSetup->soundfonts.append(sSoundFont);
00864| 		pSetup->bankoffsets.append(sBankOffset);
00865| 	}
00866| 	m_settings.endGroup();
00867| 
00868| 	// Load channel presets list.
00869| 	m_settings.beginGroup("/Presets");
00870| 	pSetup->sDefPreset = m_settings.value("/DefPreset", pSetup->sDefPresetName).toString();
00871| 	const QString sPresetPrefix = "/Preset%1";
00872| 	int iPreset = 0;
00873| 	for (;;) {
00874| 		QString sItem = m_settings.value(sPresetPrefix.arg(++iPreset)).toString();
00875| 		if (sItem.isEmpty())
00876| 			break;
00877| 		pSetup->presets.append(sItem);
00878| 	}
00879| 	m_settings.endGroup();
00880| 
00881| 	// Done with the key group?
00882| 	if (!sName.isEmpty())
00883| 		m_settings.endGroup();
00884| }
00885| 
00886| 
00887| // Save instance m_settings.
00888| void qsynthOptions::saveSetup ( qsynthSetup *pSetup, const QString& sName )
00889| {
00890| 	if (pSetup == nullptr)
00891| 		return;
00892| 
00893| 	// Begin at key group?
00894| 	if (!sName.isEmpty())
00895| 		m_settings.beginGroup("/Engine/" + sName);
00896| 
00897| 	// Save presets list...
00898| 	m_settings.beginGroup("/Presets");
00899| 	m_settings.setValue("/DefPreset", pSetup->sDefPreset);
00900| 	// Save last preset list.
00901| 	const QString sPresetPrefix = "/Preset%1";
00902| 	int iPreset = 0;
00903| 	QStringListIterator iter(pSetup->presets);
00904| 	while (iter.hasNext())
00905| 		m_settings.setValue(sPresetPrefix.arg(++iPreset), iter.next());
00906| 	// Cleanup old entries, if any...
00907| 	while (!m_settings.value(sPresetPrefix.arg(++iPreset)).toString().isEmpty())
00908| 		m_settings.remove(sPresetPrefix.arg(iPreset));
00909| 	m_settings.endGroup();
00910| 
00911| 	// Save last soundfont list.
00912| 	m_settings.beginGroup("/SoundFonts");
00913| 	const QString sSoundFontPrefix  = "/SoundFont%1";
00914| 	const QString sBankOffsetPrefix = "/BankOffset%1";
00915| 	int i = 0;
00916| 	QStringListIterator sfiter(pSetup->soundfonts);
00917| 	while (sfiter.hasNext()) {
00918| 		m_settings.setValue(sSoundFontPrefix.arg(++i), sfiter.next());
00919| 		m_settings.setValue(sBankOffsetPrefix.arg(i), pSetup->bankoffsets[i - 1]);
00920| 	}
00921| 	// Cleanup old entries, if any...
00922| 	for (;;) {
00923| 		if (m_settings.value(sSoundFontPrefix.arg(++i)).toString().isEmpty())
00924| 				break;
00925| 		m_settings.remove(sSoundFontPrefix.arg(i));
00926| 		m_settings.remove(sBankOffsetPrefix.arg(i));
00927| 	}
00928| 	m_settings.endGroup();
00929| 
00930| 	// Save last fluidsynth settings.
00931| 	m_settings.beginGroup("/Settings");
00932| 	m_settings.setValue("/DisplayName",      pSetup->sDisplayName);
00933| 	m_settings.setValue("/MidiIn",           pSetup->bMidiIn);
00934| 	m_settings.setValue("/MidiDriver",       pSetup->sMidiDriver);
00935| 	m_settings.setValue("/MidiDevice",       pSetup->sMidiDevice);
00936| 	m_settings.setValue("/MidiChannels",     pSetup->iMidiChannels);
00937| 	m_settings.setValue("/AlsaName",         pSetup->sMidiName);
00938| 	m_settings.setValue("/MidiAutoConnect",  pSetup->bMidiAutoConnect);
00939| 	m_settings.setValue("/MidiBankSelect",   pSetup->sMidiBankSelect);
00940| 	m_settings.setValue("/AudioDriver",      pSetup->sAudioDriver);
00941| 	m_settings.setValue("/AudioDevice",      pSetup->sAudioDevice);
00942| 	m_settings.setValue("/JackName",         pSetup->sJackName);
00943| 	m_settings.setValue("/JackAutoConnect",  pSetup->bJackAutoConnect);
00944| 	m_settings.setValue("/JackMulti",        pSetup->bJackMulti);
00945| 	m_settings.setValue("/WasapiExclusive",  pSetup->bWasapiExclusive);
00946| 	m_settings.setValue("/AudioChannels",    pSetup->iAudioChannels);
00947| 	m_settings.setValue("/AudioGroups",      pSetup->iAudioGroups);
00948| 	m_settings.setValue("/AudioBufSize",     pSetup->iAudioBufSize);
00949| 	m_settings.setValue("/AudioBufCount",    pSetup->iAudioBufCount);
00950| 	m_settings.setValue("/SampleFormat",     pSetup->sSampleFormat);
00951| 	m_settings.setValue("/SampleRate",       pSetup->fSampleRate);
00952| 	m_settings.setValue("/Polyphony",        pSetup->iPolyphony);
00953| 	m_settings.setValue("/ReverbActive",     pSetup->bReverbActive);
00954| 	m_settings.setValue("/ReverbRoom",       pSetup->fReverbRoom);
00955| 	m_settings.setValue("/ReverbDamp",       pSetup->fReverbDamp);
00956| 	m_settings.setValue("/ReverbWidth",      pSetup->fReverbWidth);
00957| 	m_settings.setValue("/ReverbLevel",      pSetup->fReverbLevel);
00958| 	m_settings.setValue("/ChorusActive",     pSetup->bChorusActive);
00959| 	m_settings.setValue("/ChorusNr",         pSetup->iChorusNr);
00960| 	m_settings.setValue("/ChorusLevel",      pSetup->fChorusLevel);
00961| 	m_settings.setValue("/ChorusSpeed",      pSetup->fChorusSpeed);
00962| 	m_settings.setValue("/ChorusDepth",      pSetup->fChorusDepth);
00963| 	m_settings.setValue("/ChorusType",       pSetup->iChorusType);
00964| 	m_settings.setValue("/LadspaActive",     pSetup->bLadspaActive);
00965| 	m_settings.setValue("/Gain",             pSetup->fGain);
00966| 	m_settings.setValue("/Server",           pSetup->bServer);
00967| 	m_settings.setValue("/MidiDump",         pSetup->bMidiDump);
00968| 	m_settings.setValue("/Verbose",          pSetup->bVerbose);
00969| 	m_settings.beginGroup("/Custom");
00970| 	m_settings.remove(QString());
00971| 	qsynthSetup::Settings::ConstIterator iter2
00972| 		= pSetup->settings.constBegin();
00973| 	const qsynthSetup::Settings::ConstIterator& iter2_end
00974| 		= pSetup->settings.constEnd();
00975| 	for ( ; iter2 != iter2_end; ++iter2)
00976| 		m_settings.setValue("/" + iter2.key(), iter2.value());
00977| 	m_settings.endGroup();
00978| 	m_settings.endGroup();
00979| 
00980| 
00981| 	// Done with the key group?
00982| 	if (!sName.isEmpty())
00983| 		m_settings.endGroup();
00984| }
00985| 
00986| 
00987| //---------------------------------------------------------------------------
00988| // Preset management methods.
00989| 
00990| bool qsynthOptions::loadPreset ( qsynthEngine *pEngine, const QString& sPreset )
00991| {
00992| 	if (pEngine == nullptr || pEngine->pSynth == nullptr)
00993| 		return false;
00994| 
00995| 	qsynthSetup *pSetup = pEngine->setup();
00996| 	if (pSetup == nullptr)
00997| 		return false;
00998| 
00999| 	QString sSuffix;
01000| 	if (sPreset != pSetup->sDefPresetName && !sPreset.isEmpty()) {
01001| 		sSuffix = '/' + sPreset;
01002| 		// Check if on list.
01003| 		if (!pSetup->presets.contains(sPreset))
01004| 				return false;
01005| 	}
01006| 
01007| 	// Begin at key group?
01008| 	if (!pEngine->isDefault())
01009| 		m_settings.beginGroup("/Engine/" + pEngine->name());
01010| 
01011| 	// Load as current presets.
01012| #ifdef CONFIG_FLUID_UNSET_PROGRAM
01013| 	int iChannelsSet = 0;
01014| #endif
01015| 	const QString sPrefix = "/Chan%1";
01016| 	m_settings.beginGroup("/Preset" + sSuffix);
01017| 	int iChannels = ::fluid_synth_count_midi_channels(pEngine->pSynth);
01018| 	for (int iChan = 0; iChan < iChannels; iChan++) {
01019| 		QString sEntry = m_settings.value(sPrefix.arg(iChan + 1)).toString();
01020| 		if (!sEntry.isEmpty() && iChan == sEntry.section(':', 0, 0).toInt()) {
01021| 			::fluid_synth_bank_select(pEngine->pSynth, iChan,
01022| 				sEntry.section(':', 1, 1).toInt());
01023| 			::fluid_synth_program_change(pEngine->pSynth, iChan,
01024| 				sEntry.section(':', 2, 2).toInt());
01025| 		#ifdef CONFIG_FLUID_UNSET_PROGRAM
01026| 			++iChannelsSet;
01027| 		#endif
01028| 		}
01029| 	#ifdef CONFIG_FLUID_UNSET_PROGRAM
01030| 		else ::fluid_synth_unset_program(pEngine->pSynth, iChan);
01031| 	#endif
01032| 	}
01033| 	m_settings.endGroup();
01034| 
01035| 	// Done with the key group?
01036| 	if (!pEngine->isDefault())
01037| 		m_settings.endGroup();
01038| 
01039| #ifdef CONFIG_FLUID_UNSET_PROGRAM
01040| 	// If there's none channels set (eg. empty/blank preset)
01041| 	// then fallback to old default fill up all the channels
01042| 	// according to available soundfont stack.
01043| 	if (iChannelsSet < 1) {
01044| 		int iProg = 0;
01045| 		for (int iChan = 0; iChan < iChannels; iChan++) {
01046| 			::fluid_synth_bank_select(pEngine->pSynth, iChan, 0);
01047| 			::fluid_synth_program_change(pEngine->pSynth, iChan, iProg);
01048| 			++iProg;
01049| 		}
01050| 	}
01051| #endif
01052| 
01053| 	// Recommended to post-stabilize things around.
01054| 	::fluid_synth_program_reset(pEngine->pSynth);
01055| 
01056| 	return true;
01057| }
01058| 
01059| bool qsynthOptions::savePreset ( qsynthEngine *pEngine, const QString& sPreset )
01060| {
01061| 	if (pEngine == nullptr || pEngine->pSynth == nullptr)
01062| 		return false;
01063| 
01064| 	qsynthSetup *pSetup = pEngine->setup();
01065| 	if (pSetup == nullptr)
01066| 		return false;
01067| 
01068| 	QString sSuffix;
01069| 	if (sPreset != pSetup->sDefPresetName && !sPreset.isEmpty()) {
01070| 		sSuffix = '/' + sPreset;
01071| 		// Append to list if not already.
01072| 		if (!pSetup->presets.contains(sPreset))
01073| 				pSetup->presets.prepend(sPreset);
01074| 	}
01075| 
01076| 	// Begin at key group?
01077| 	if (!pEngine->isDefault())
01078| 		m_settings.beginGroup("/Engine/" + pEngine->name());
01079| 
01080| 	// Unload current presets.
01081| 	const QString sPrefix = "/Chan%1";
01082| 	m_settings.beginGroup("/Preset" + sSuffix);
01083| 	int iChannels = ::fluid_synth_count_midi_channels(pEngine->pSynth);
01084| 	int iChan = 0;
01085| 	for ( ; iChan < iChannels; iChan++) {
01086| 	#ifdef CONFIG_FLUID_CHANNEL_INFO
01087| 		fluid_synth_channel_info_t info;
01088| 		::memset(&info, 0, sizeof(info));
01089| 		::fluid_synth_get_channel_info(pEngine->pSynth, iChan, &info);
01090| 		if (info.assigned) {
01091| 		#ifdef CONFIG_FLUID_BANK_OFFSET
01092| 			info.bank += ::fluid_synth_get_bank_offset(pEngine->pSynth, info.sfont_id);
01093| 		#endif
01094| 			QString sEntry = QString::number(iChan);
01095| 			sEntry += ':';
01096| 			sEntry += QString::number(info.bank);
01097| 			sEntry += ':';
01098| 			sEntry += QString::number(info.program);
01099| 			m_settings.setValue(sPrefix.arg(iChan + 1), sEntry);
01100| 		}
01101| 	#else
01102| 		fluid_preset_t *pPreset = ::fluid_synth_get_channel_preset(pEngine->pSynth, iChan);
01103| 		if (pPreset) {
01104| 		#ifdef CONFIG_FLUID_PRESET_GET_BANKNUM
01105| 			int iBank = ::fluid_preset_get_banknum(pPreset);
01106| 		#else
01107| 			int iBank = pPreset->get_banknum(pPreset);
01108| 		#endif
01109| 		#ifdef CONFIG_FLUID_BANK_OFFSET
01110| 			int iSFID = 0;
01111| 		#ifdef CONFIG_FLUID_PRESET_GET_SFONT
01112| 			fluid_sfont_t *pSoundFont = ::fluid_preset_get_sfont(pPreset);
01113| 		#else
01114| 			fluid_sfont_t *pSoundFont = pPreset->sfont;
01115| 		#endif
01116| 			if (pSoundFont) {
01117| 			#ifdef CONFIG_FLUID_SFONT_GET_ID
01118| 				iSFID = ::fluid_sfont_get_id(pSoundFont);
01119| 			#else
01120| 				iSFID = pSoundFont->id;
01121| 			#endif
01122| 			}
01123| 			iBank += ::fluid_synth_get_bank_offset(pEngine->pSynth, iSFID);
01124| 		#endif
01125| 		#ifdef CONFIG_FLUID_PRESET_GET_NUM
01126| 			const int iProg = ::fluid_preset_get_num(pPreset);
01127| 		#else
01128| 			const int iProg = pPreset->get_num(pPreset);
01129| 		#endif
01130| 			QString sEntry = QString::number(iChan);
01131| 			sEntry += ':';
01132| 			sEntry += QString::number(iBank);
01133| 			sEntry += ':';
01134| 			sEntry += QString::number(iProg);
01135| 			m_settings.setValue(sPrefix.arg(iChan + 1), sEntry);
01136| 		}
01137| 	#endif
01138| 		else m_settings.remove(sPrefix.arg(iChan + 1));
01139| 	}
01140| 	// Cleanup old entries, if any...
01141| 	while (!m_settings.value(sPrefix.arg(++iChan)).toString().isEmpty())
01142| 		m_settings.remove(sPrefix.arg(iChan));
01143| 	m_settings.endGroup();
01144| 
01145| 	// Done with the key group?
01146| 	if (!pEngine->isDefault())
01147| 		m_settings.endGroup();
01148| 
01149| 	return true;
01150| }
01151| 
01152| bool qsynthOptions::deletePreset ( qsynthEngine *pEngine, const QString& sPreset )
01153| {
01154| 	if (pEngine == nullptr)
01155| 		return false;
01156| 
01157| 	qsynthSetup *pSetup = pEngine->setup();
01158| 	if (pSetup == nullptr)
01159| 		return false;
01160| 
01161| 	QString sPrefix;
01162| 	if (!pEngine->isDefault())
01163| 		sPrefix = "/Engine/" + pEngine->name();
01164| 	QString sSuffix;
01165| 	if (sPreset != pSetup->sDefPresetName && !sPreset.isEmpty()) {
01166| 		sSuffix = "/" + sPreset;
01167| 		int iPreset = pSetup->presets.indexOf(sPreset);
01168| 		if (iPreset < 0)
01169| 				return false;
01170| 		pSetup->presets.removeAt(iPreset);
01171| 		m_settings.remove(sPrefix + "/Preset" + sSuffix);
01172| 	}
01173| 
01174| 	return true;
01175| }
01176| 
01177| 
01178| //---------------------------------------------------------------------------
01179| // Combo box history persistence helper implementation.
01180| 
01181| void qsynthOptions::loadComboBoxHistory ( QComboBox *pComboBox, int iLimit )
01182| {
01183| 	const bool bBlockSignals = pComboBox->blockSignals(true);
01184| 
01185| 	// Load combobox list from configuration settings file...
01186| 	m_settings.beginGroup("/History/" + pComboBox->objectName());
01187| 
01188| 	if (m_settings.childKeys().count() > 0) {
01189| 		pComboBox->setUpdatesEnabled(false);
01190| 		pComboBox->setDuplicatesEnabled(false);
01191| 		pComboBox->clear();
01192| 		for (int i = 0; i < iLimit; ++i) {
01193| 			const QString& sText = m_settings.value(
01194| 				"/Item" + QString::number(i + 1)).toString();
01195| 			if (sText.isEmpty())
01196| 				break;
01197| 			pComboBox->addItem(sText);
01198| 		}
01199| 		pComboBox->setUpdatesEnabled(true);
01200| 	}
01201| 
01202| 	m_settings.endGroup();
01203| 
01204| 	pComboBox->blockSignals(bBlockSignals);
01205| }
01206| 
01207| 
01208| void qsynthOptions::saveComboBoxHistory ( QComboBox *pComboBox, int iLimit )
01209| {
01210| 	const bool bBlockSignals = pComboBox->blockSignals(true);
01211| 
01212| 	int iCount = pComboBox->count();
01213|  
01214| 	// Add current text as latest item (if not blank)...
01215| 	const QString& sCurrentText = pComboBox->currentText();
01216| 	if (!sCurrentText.isEmpty()) {
01217| 		for (int i = 0; i < iCount; ++i) {
01218| 			const QString& sText = pComboBox->itemText(i);
01219| 			if (sText == sCurrentText) {
01220| 				pComboBox->removeItem(i);
01221| 				--iCount;
01222| 				break;
01223| 			}
01224| 		}
01225| 		pComboBox->insertItem(0, sCurrentText);
01226| 		pComboBox->setCurrentIndex(0);
01227| 		++iCount;
01228| 	}
01229| 
01230| 	while (iCount >= iLimit)
01231| 		pComboBox->removeItem(--iCount);
01232| 
01233| 	// Save combobox list to configuration settings file...
01234| 	m_settings.beginGroup("/History/" + pComboBox->objectName());
01235| 	for (int i = 0; i < iCount; ++i) {
01236| 		const QString& sText = pComboBox->itemText(i);
01237| 		if (sText.isEmpty())
01238| 			break;
01239| 		m_settings.setValue("/Item" + QString::number(i + 1), sText);
01240| 	}
01241| 	m_settings.endGroup();
01242| 
01243| 	pComboBox->blockSignals(bBlockSignals);
01244| }
01245| 
01246| 
01247| //---------------------------------------------------------------------------
01248| // Widget geometry persistence helper methods.
01249| 
01250| void qsynthOptions::loadWidgetGeometry ( QWidget *pWidget, bool bVisible )
01251| {
01252| 	// Try to restore old form window positioning.
01253| 	if (pWidget) {
01254| 	//	if (bVisible) pWidget->show(); -- force initial exposure?
01255| 		m_settings.beginGroup("/Geometry/" + pWidget->objectName());
01256| 	#if QT_VERSION >= QT_VERSION_CHECK(5, 0, 0)
01257| 		const QByteArray& geometry
01258| 			= m_settings.value("/geometry").toByteArray();
01259| 		if (geometry.isEmpty()) {
01260| 			QWidget *pParent = pWidget->parentWidget();
01261| 			if (pParent)
01262| 				pParent = pParent->window();
01263| 		#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
01264| 			if (pParent == nullptr)
01265| 				pParent = QApplication::desktop();
01266| 		#endif
01267| 			if (pParent) {
01268| 				QRect wrect(pWidget->geometry());
01269| 				wrect.moveCenter(pParent->geometry().center());
01270| 				pWidget->move(wrect.topLeft());
01271| 			}
01272| 		} else {
01273| 			pWidget->restoreGeometry(geometry);
01274| 		}
01275| 	#else//--LOAD_OLD_GEOMETRY
01276| 		QPoint wpos;
01277| 		QSize  wsize;
01278| 		wpos.setX(m_settings.value("/x", -1).toInt());
01279| 		wpos.setY(m_settings.value("/y", -1).toInt());
01280| 		wsize.setWidth(m_settings.value("/width", -1).toInt());
01281| 		wsize.setHeight(m_settings.value("/height", -1).toInt());
01282| 		if (wpos.x() > 0 && wpos.y() > 0)
01283| 			pWidget->move(wpos);
01284| 		if (wsize.width() > 0 && wsize.height() > 0)
01285| 			pWidget->resize(wsize);
01286| 	#endif
01287| 	//	else
01288| 	//	pWidget->adjustSize();
01289| 		if (!bVisible)
01290| 			bVisible = m_settings.value("/visible", false).toBool();
01291| 		if (bVisible && !bStartMinimized)
01292| 			pWidget->show();
01293| 		else
01294| 			pWidget->hide();
01295| 		m_settings.endGroup();
01296| 	}
01297| }
01298| 
01299| 
01300| void qsynthOptions::saveWidgetGeometry ( QWidget *pWidget, bool bVisible )
01301| {
01302| 	// Try to save form window position...
01303| 	// (due to X11 window managers ideossincrasies, we better
01304| 	// only save the form geometry while its up and visible)
01305| 	if (pWidget) {
01306| 		m_settings.beginGroup("/Geometry/" + pWidget->objectName());
01307| 	#if QT_VERSION >= QT_VERSION_CHECK(5, 0, 0)
01308| 		m_settings.setValue("/geometry", pWidget->saveGeometry());
01309| 	#else//--SAVE_OLD_GEOMETRY
01310| 		const QPoint& wpos  = pWidget->pos();
01311| 		const QSize&  wsize = pWidget->size();
01312| 		m_settings.setValue("/x", wpos.x());
01313| 		m_settings.setValue("/y", wpos.y());
01314| 		m_settings.setValue("/width", wsize.width());
01315| 		m_settings.setValue("/height", wsize.height());
01316| 	#endif
01317| 		if (!bVisible) bVisible = pWidget->isVisible();
01318| 		m_settings.setValue("/visible", bVisible && !bStartMinimized);
01319| 		m_settings.endGroup();
01320| 	}
01321| }
01322| 
01323| 
01324| // end of qsynthOptions.cpp
01325| 
01326| 

(End of file - total 1326 lines)
</file>
```
```

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/src/qsynthEngine.cpp"
}
```
**Output:**
```
<file>
00001| // qsynthEngine.cpp
00002| //
00003| /****************************************************************************
00004|    Copyright (C) 2003-2019, rncbc aka Rui Nuno Capela. All rights reserved.
00005| 
00006|    This program is free software; you can redistribute it and/or
00007|    modify it under the terms of the GNU General Public License
00008|    as published by the Free Software Foundation; either version 2
00009|    of the License, or (at your option) any later version.
00010| 
00011|    This program is distributed in the hope that it will be useful,
00012|    but WITHOUT ANY WARRANTY; without even the implied warranty of
00013|    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
00014|    GNU General Public License for more details.
00015| 
00016|    You should have received a copy of the GNU General Public License along
00017|    with this program; if not, write to the Free Software Foundation, Inc.,
00018|    51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
00019| 
00020| *****************************************************************************/
00021| 
00022| #include "qsynthEngine.h"
00023| 
00024| 
00025| //-------------------------------------------------------------------------
00026| // qsynthEngine - Meta-fluidsynth engine structure class.
00027| //
00028| 
00029| // Constructor.
00030| qsynthEngine::qsynthEngine ( qsynthOptions *pOptions, const QString& sName )
00031| {
00032| 	// We're the default (first) engine whether we've given a name...
00033| 	m_bDefault = sName.isEmpty();
00034| 	if (m_bDefault) {
00035| 		m_pSetup = pOptions->defaultSetup();
00036| 	} else {
00037| 		m_pSetup = new qsynthSetup();
00038| 		pOptions->loadSetup(m_pSetup, sName);
00039| 	}
00040| 
00041| 	// From now on, we must have a name.
00042| 	m_sName = m_pSetup->sDisplayName;
00043| 
00044| 	pSynth       = nullptr;
00045| 	pAudioDriver = nullptr;
00046| 	pMidiRouter  = nullptr;
00047| 	pMidiDriver  = nullptr;
00048| 	pPlayer      = nullptr;
00049| 	pServer      = nullptr;
00050| 
00051| 	iMidiEvent = 0;
00052| 	iMidiState = 0;
00053| 
00054| 	bMeterEnabled  = false;
00055| 	fMeterValue[0] = 0.0f;
00056| 	fMeterValue[1] = 0.0f;
00057| }
00058| 
00059| 
00060| // Default destructor.
00061| qsynthEngine::~qsynthEngine (void)
00062| {
00063| 	if (!m_bDefault && m_pSetup) {
00064| 		delete m_pSetup;
00065| 		m_pSetup = nullptr;
00066| 	}
00067| }
00068| 
00069| // Engine predicate.
00070| bool qsynthEngine::isDefault (void) const
00071| {
00072| 	return m_bDefault;
00073| }
00074| 
00075| 
00076| // Engine setup accessor.
00077| qsynthSetup *qsynthEngine::setup (void)
00078| {
00079| 	return m_pSetup;
00080| }
00081| 
00082| // Engine name accessors.
00083| const QString& qsynthEngine::name (void) const
00084| {
00085| 	return m_sName;
00086| }
00087| 
00088| void qsynthEngine::setName ( const QString& sName )
00089| {
00090| 	m_sName = sName;
00091| }
00092| 
00093| 
00094| // end of qsynthEngine.cpp
00095| 

(End of file - total 95 lines)
</file>
```
```

---

## Assistant (Plan · minimax-m2.1-free · 6.9s)

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/src/qsynthSetup.h"
}
```
**Output:**
```
<file>
00001| // qsynthSetup.h
00002| //
00003| /****************************************************************************
00004|    Copyright (C) 2003-2024, rncbc aka Rui Nuno Capela. All rights reserved.
00005| 
00006|    This program is free software; you can redistribute it and/or
00007|    modify it under the terms of the GNU General Public License
00008|    as published by the Free Software Foundation; either version 2
00009|    of the License, or (at your option) any later version.
00010| 
00011|    This program is distributed in the hope that it will be useful,
00012|    but WITHOUT ANY WARRANTY; without even the implied warranty of
00013|    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
00014|    GNU General Public License for more details.
00015| 
00016|    You should have received a copy of the GNU General Public License along
00017|    with this program; if not, write to the Free Software Foundation, Inc.,
00018|    51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
00019| 
00020| *****************************************************************************/
00021| 
00022| #ifndef __qsynthSetup_h
00023| #define __qsynthSetup_h
00024| 
00025| #include <QStringList>
00026| #include <QSettings>
00027| 
00028| #include <QHash>
00029| 
00030| #include <fluidsynth.h>
00031| 
00032| 
00033| //-------------------------------------------------------------------------
00034| // qsynthSetup - Prototype settings class.
00035| //
00036| 
00037| class qsynthSetup
00038| {
00039| public:
00040| 
00041| 	// Constructor.
00042| 	qsynthSetup();
00043| 	// Default destructor.
00044| 	~qsynthSetup();
00045| 
00046| 	// Settings cache realization.
00047| 	void realize();
00048| 
00049| 	// Fluidsynth settings accessor.
00050| 	fluid_settings_t *fluid_settings() const;
00051| 
00052| 	// Setup display name.
00053| 	QString sDisplayName;
00054| 
00055| 	// Settings variables.
00056| 	bool    bMidiIn;
00057| 	QString sMidiDriver;
00058| 	QString sMidiDevice;
00059| 	QString sMidiBankSelect;
00060| 	int     iMidiChannels;
00061| 	QString sMidiName;
00062| 	bool    bMidiAutoConnect;
00063| 	QString sAudioDriver;
00064| 	QString sAudioDevice;
00065| 	QString sJackName;
00066| 	bool    bJackAutoConnect;
00067| 	bool    bJackMulti;
00068| 	int     iAudioChannels;
00069| 	int     iAudioGroups;
00070| 	int     iAudioBufSize;
00071| 	int     iAudioBufCount;
00072| 	QString sSampleFormat;
00073| 	float   fSampleRate;
00074|     bool    bWasapiExclusive;
00075| 	int     iPolyphony;
00076| 	bool    bReverbActive;
00077| 	double  fReverbRoom;
00078| 	double  fReverbDamp;
00079| 	double  fReverbWidth;
00080| 	double  fReverbLevel;
00081| 	bool    bChorusActive;
00082| 	int     iChorusNr;
00083| 	double  fChorusLevel;
00084| 	double  fChorusSpeed;
00085| 	double  fChorusDepth;
00086| 	int     iChorusType;
00087| 	bool    bLadspaActive;
00088| 	float   fGain;
00089| 	bool    bServer;
00090| 	bool    bMidiDump;
00091| 	bool    bVerbose;
00092| 
00093| 	// Optional options.
00094| 	QStringList options;
00095| 
00096| 	// Optional file lists.
00097| 	QStringList soundfonts;
00098| 	QStringList bankoffsets;
00099| 	QStringList midifiles;
00100| 
00101| 	// Current (translated) preset name.
00102| 	QString sDefPresetName;
00103| 
00104| 	// Current (default) preset name.
00105| 	QString sDefPreset;
00106| 	// Available presets list.
00107| 	QStringList presets;
00108| 
00109| 	// Custom settings map.
00110| 	using Settings = QHash<QString, QString>;
00111| 
00112| 	Settings settings;
00113| 
00114| private:
00115| 
00116| 	// Fluidsynth settings member variable.
00117| 	fluid_settings_t *m_pFluidSettings;
00118| };
00119| 
00120| 
00121| #endif  // __qsynthSetup_h
00122| 
00123| 
00124| // end of qsynthSetup.h
00125| 

(End of file - total 125 lines)
</file>
```
```

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/src/qsynthSetup.cpp"
}
```
**Output:**
```
<file>
00001| // qsynthSetup.cpp
00002| //
00003| /****************************************************************************
00004|    Copyright (C) 2003-2024, rncbc aka Rui Nuno Capela. All rights reserved.
00005| 
00006|    This program is free software; you can redistribute it and/or
00007|    modify it under the terms of the GNU General Public License
00008|    as published by the Free Software Foundation; either version 2
00009|    of the License, or (at your option) any later version.
00010| 
00011|    This program is distributed in the hope that it will be useful,
00012|    but WITHOUT ANY WARRANTY; without even the implied warranty of
00013|    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
00014|    GNU General Public License for more details.
00015| 
00016|    You should have received a copy of the GNU General Public License along
00017|    with this program; if not, write to the Free Software Foundation, Inc.,
00018|    51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
00019| 
00020| *****************************************************************************/
00021| 
00022| #include "qsynthAbout.h"
00023| #include "qsynthSetup.h"
00024| 
00025| #include <QObject>
00026| 
00027| 
00028| //-------------------------------------------------------------------------
00029| // qsynthSetup - Prototype settings structure.
00030| //
00031| 
00032| // Constructor.
00033| qsynthSetup::qsynthSetup (void)
00034| {
00035| 	m_pFluidSettings = nullptr;
00036| 
00037| 	sDefPresetName = QObject::tr("(default)");
00038| }
00039| 
00040| 
00041| // Default Destructor.
00042| qsynthSetup::~qsynthSetup (void)
00043| {
00044| 	if (m_pFluidSettings)
00045| 		::delete_fluid_settings(m_pFluidSettings);
00046| 
00047| 	m_pFluidSettings = nullptr;
00048| }
00049| 
00050| 
00051| // Fluidsynth settings accessor.
00052| fluid_settings_t *qsynthSetup::fluid_settings (void) const
00053| {
00054| 	return m_pFluidSettings;
00055| }
00056| 
00057| 
00058| //-------------------------------------------------------------------------
00059| // Settings cache realization.
00060| //
00061| 
00062| void qsynthSetup::realize (void)
00063| {
00064| 	if (m_pFluidSettings)
00065| 		::delete_fluid_settings(m_pFluidSettings);
00066| 
00067| 	m_pFluidSettings = ::new_fluid_settings();
00068| 
00069| 	// The 'groups' setting is only relevant for LADSPA operation
00070| 	// If not given, set number groups to number of audio channels, because
00071| 	// they are the same (there is nothing between synth output and 'sound card')
00072| 	if ((iAudioGroups == 0) && (iAudioChannels != 0))
00073| 		iAudioGroups = iAudioChannels;
00074| 
00075| 	// We'll need these to avoid pedandic compiler warnings...
00076| 	char *pszKey;
00077| #if FLUIDSYNTH_VERSION_MAJOR < 2
00078| 	char *pszVal;
00079| #endif
00080| 
00081| 	// First we'll force all other conmmand line options...
00082| 	if (!sMidiDriver.isEmpty()) {
00083| 		pszKey = (char *) "midi.driver";
00084| 		::fluid_settings_setstr(m_pFluidSettings, pszKey,
00085| 			sMidiDriver.toLocal8Bit().data());
00086| 	}
00087| 	if (sMidiDriver == "alsa_seq" || sMidiDriver == "coremidi") {
00088| 		QString sKey = "midi." + sMidiDriver + ".id";
00089| 		if (!sMidiName.isEmpty()) {
00090| 			::fluid_settings_setstr(m_pFluidSettings,
00091| 				sKey.toLocal8Bit().data(),
00092| 				sMidiName.toLocal8Bit().data());
00093| 		}
00094| 	}
00095| 	else
00096| 	if (!sMidiDevice.isEmpty()) {
00097| 		QString sMidiKey = "midi.";
00098| 		if (sMidiDriver == "alsa_raw")
00099| 			sMidiKey += "alsa";
00100| 		else
00101| 			sMidiKey += sMidiDriver;
00102| 		sMidiKey += ".device";
00103| 		::fluid_settings_setstr(m_pFluidSettings,
00104| 			sMidiKey.toLocal8Bit().data(),
00105| 			sMidiDevice.toLocal8Bit().data());
00106| 	}
00107| #if FLUIDSYNTH_VERSION_MAJOR >= 2
00108| 	pszKey = (char *) "midi.autoconnect";
00109| 	::fluid_settings_setint(m_pFluidSettings, pszKey,
00110| 		int(bMidiAutoConnect));
00111| #endif
00112| 
00113| 	if (!sAudioDriver.isEmpty()) {
00114| 		pszKey = (char *) "audio.driver";
00115| 		::fluid_settings_setstr(m_pFluidSettings, pszKey,
00116| 			sAudioDriver.toLocal8Bit().data());
00117| 	}
00118| 	if (!sAudioDevice.isEmpty()) {
00119| 		QString sAudioKey = "audio." + sAudioDriver + '.';
00120| 		if (sAudioDriver == "file")
00121| 			sAudioKey += "name";
00122| 		else
00123| 			sAudioKey += "device";
00124| 		::fluid_settings_setstr(m_pFluidSettings,
00125| 			sAudioKey.toLocal8Bit().data(),
00126| 			sAudioDevice.toLocal8Bit().data());
00127| 	}
00128| 	if (!sJackName.isEmpty()) {
00129| 		pszKey = (char *) "audio.jack.id";
00130| 		::fluid_settings_setstr(m_pFluidSettings, pszKey,
00131| 			sJackName.toLocal8Bit().data());
00132| 	}
00133| 
00134| 	pszKey = (char *) "audio.jack.autoconnect";
00135| 	::fluid_settings_setint(m_pFluidSettings, pszKey,
00136| 		int(bJackAutoConnect));
00137| 
00138| 	pszKey = (char *) "audio.jack.multi";
00139| #if FLUIDSYNTH_VERSION_MAJOR < 2
00140| 	pszVal = (char *) (bJackMulti ? "yes" : "no");
00141| 	::fluid_settings_setstr(m_pFluidSettings, pszKey, pszVal);
00142| #else
00143| 	::fluid_settings_setint(m_pFluidSettings, pszKey, int(bJackMulti));
00144| #endif
00145| 
00146| #if (FLUIDSYNTH_VERSION_MAJOR >= 2 && FLUIDSYNTH_VERSION_MINOR >= 2) || (FLUIDSYNTH_VERSION_MAJOR > 2)
00147| #if defined(Q_OS_WINDOWS)
00148| 	pszKey = (char *) "audio.wasapi.exclusive-mode";
00149| 	::fluid_settings_setint(m_pFluidSettings, pszKey,
00150| 		int(bWasapiExclusive));
00151| #endif
00152| #endif
00153| 
00154| 	if (!sSampleFormat.isEmpty()) {
00155| 		pszKey = (char *) "audio.sample-format";
00156| 		::fluid_settings_setstr(m_pFluidSettings, pszKey,
00157| 			sSampleFormat.toLocal8Bit().data());
00158| 	}
00159| 	if (iAudioBufSize > 0) {
00160| 		pszKey = (char *) "audio.period-size";
00161| 		::fluid_settings_setint(m_pFluidSettings, pszKey,
00162| 			iAudioBufSize);
00163| 	}
00164| 	if (iAudioBufCount > 0) {
00165| 		pszKey = (char *) "audio.periods";
00166| 		::fluid_settings_setint(m_pFluidSettings, pszKey,
00167| 			iAudioBufCount);
00168| 	}
00169| 	if (iMidiChannels > 0) {
00170| 		pszKey = (char *) "synth.midi-channels";
00171| 		::fluid_settings_setint(m_pFluidSettings, pszKey,
00172| 			iMidiChannels);
00173| 	}
00174| 
00175| 	pszKey = (char *) "synth.midi-bank-select";
00176| 	::fluid_settings_setstr(m_pFluidSettings, pszKey,
00177| 		sMidiBankSelect.toLocal8Bit().data());
00178| 
00179| 	if (iAudioChannels > 0) {
00180| 		pszKey = (char *) "synth.audio-channels";
00181| 		::fluid_settings_setint(m_pFluidSettings, pszKey,
00182| 			iAudioChannels);
00183| 	}
00184| 	if (iAudioChannels > 1) {
00185| 		pszKey = (char *) "synth.effects-groups";
00186| 		::fluid_settings_setint(m_pFluidSettings, pszKey,
00187| 			iAudioChannels / 2);
00188| 	}
00189| 	if (iAudioGroups > 0) {
00190| 		pszKey = (char *) "synth.audio-groups";
00191| 		::fluid_settings_setint(m_pFluidSettings, pszKey,
00192| 			iAudioGroups);
00193| 	}
00194| 	if (fSampleRate > 0.0f) {
00195| 		pszKey = (char *) "synth.sample-rate";
00196| 		::fluid_settings_setnum(m_pFluidSettings, pszKey,
00197| 			double(fSampleRate));
00198| 	}
00199| 	if (iPolyphony > 0) {
00200| 		pszKey = (char *) "synth.polyphony";
00201| 		::fluid_settings_setint(m_pFluidSettings, pszKey,
00202| 			iPolyphony);
00203| 	}
00204| #if 0//Gain is set on realtime (don't need to set it here)
00205| 	if (fGain > 0.0f) {
00206| 		pszKey = (char *) "synth.gain";
00207| 		::fluid_settings_setnum(m_pFluidSettings, pszKey,
00208| 			double(fGain));
00209| 	}
00210| #endif
00211| 
00212| 	pszKey = (char *) "synth.reverb.active";
00213| #if FLUIDSYNTH_VERSION_MAJOR < 2
00214| 	pszVal = (char *) (bReverbActive ? "yes" : "no");
00215| 	::fluid_settings_setstr(m_pFluidSettings, pszKey, pszVal);
00216| #else
00217| 	::fluid_settings_setint(m_pFluidSettings, pszKey, int(bReverbActive));
00218| #endif
00219| 
00220| 	pszKey = (char *) "synth.chorus.active";
00221| #if FLUIDSYNTH_VERSION_MAJOR < 2
00222| 	pszVal = (char *) (bChorusActive ? "yes" : "no");
00223| 	::fluid_settings_setstr(m_pFluidSettings, pszKey, pszVal);
00224| #else
00225| 	::fluid_settings_setint(m_pFluidSettings, pszKey, int(bChorusActive));
00226| #endif
00227| 
00228| 
00229| 	pszKey = (char *) "synth.ladspa.active";
00230| #if FLUIDSYNTH_VERSION_MAJOR < 2
00231| 	pszVal = (char *) (bLadspaActive ? "yes" : "no");
00232| 	::fluid_settings_setstr(m_pFluidSettings, pszKey, pszVal);
00233| #else
00234| 	::fluid_settings_setint(m_pFluidSettings, pszKey, int(bLadspaActive));
00235| #endif
00236| 
00237| 
00238| #if FLUIDSYNTH_VERSION_MAJOR < 2
00239| 	pszKey = (char *) "synth.dump";
00240| 	pszVal = (char *) (bMidiDump ? "yes" : "no");
00241| 	::fluid_settings_setstr(m_pFluidSettings, pszKey, pszVal);
00242| #endif
00243| 
00244| 	pszKey = (char *) "synth.verbose";
00245| #if FLUIDSYNTH_VERSION_MAJOR < 2
00246| 	pszVal = (char *) (bVerbose ? "yes" : "no");
00247| 	::fluid_settings_setstr(m_pFluidSettings, pszKey, pszVal);
00248| #else
00249| 	::fluid_settings_setint(m_pFluidSettings, pszKey, int(bVerbose));
00250| #endif
00251| 
00252| 	// We get command-line supplied options...
00253| 	QStringListIterator options_iter(options);
00254| 	while (options_iter.hasNext()) {
00255| 		const QString& sOpt = options_iter.next();
00256| 		const QString& sKey = sOpt.section('=', 0, 0);
00257| 		const QString& sVal = sOpt.section('=', 1, 1);
00258| 		settings.insert(sKey, sVal);
00259| 	}
00260| 	options.clear();
00261| 
00262| 	// Last we set custom settings...
00263| 	QStringList keys;
00264| 	Settings::ConstIterator iter = settings.constBegin();
00265| 	const Settings::ConstIterator& iter_end = settings.constEnd();
00266| 	for ( ; iter != iter_end; ++iter) {
00267| 		const QString& sKey = iter.key();
00268| 		const QString& sVal = iter.value();
00269| 		QByteArray tmp = sKey.toLocal8Bit();
00270| 		pszKey = tmp.data();
00271| 		switch (::fluid_settings_get_type(m_pFluidSettings, pszKey)) {
00272| 		case FLUID_INT_TYPE:
00273| 		{
00274| 			const int iValue = sVal.toInt();
00275| 		#ifdef CONFIG_FLUID_SETTINGS_GETINT_DEFAULT
00276| 			int iDefValue = 0;
00277| 			::fluid_settings_getint_default(m_pFluidSettings, pszKey, &iDefValue);
00278| 		#else
00279| 			const int fDefValue = ::fluid_settings_getint_default(m_pFluidSettings, pszKey);
00280| 		#endif
00281| 			if (iDefValue == iValue) {
00282| 				keys.append(sKey);
00283| 			} else {
00284| 				::fluid_settings_setint(m_pFluidSettings, pszKey, iValue);
00285| 			}
00286| 			break;
00287| 		}
00288| 		case FLUID_NUM_TYPE:
00289| 		{
00290| 			const double fValue = sVal.toDouble();
00291| 		#ifdef CONFIG_FLUID_SETTINGS_GETNUM_DEFAULT
00292| 			double fDefValue = 0.0;
00293| 			::fluid_settings_getnum_default(m_pFluidSettings, pszKey, &fDefValue);
00294| 		#else
00295| 			const double fDefValue = ::fluid_settings_getnum_default(m_pFluidSettings, pszKey);
00296| 		#endif
00297| 			if (fDefValue == fValue) {
00298| 				keys.append(sKey);
00299| 			} else {
00300| 				::fluid_settings_setnum(m_pFluidSettings, pszKey, fValue);
00301| 			}
00302| 			break;
00303| 		}
00304| 		case FLUID_STR_TYPE:
00305| 		default:
00306| 		{
00307| 		#ifdef CONFIG_FLUID_SETTINGS_GETSTR_DEFAULT
00308| 			char *pszDefValue = nullptr;
00309| 			::fluid_settings_getstr_default(m_pFluidSettings, pszKey, &pszDefValue);
00310| 		#else
00311| 			const char *pszDefValue = ::fluid_settings_getstr_default(m_pFluidSettings, pszKey);
00312| 		#endif
00313| 			if ((pszDefValue == nullptr) ||
00314| 				(QString::fromLocal8Bit(pszDefValue) == sVal)) {
00315| 				keys.append(sKey);
00316| 			} else {
00317| 				::fluid_settings_setstr(m_pFluidSettings, pszKey,
00318| 					sVal.toLocal8Bit().data());
00319| 			}
00320| 			break;
00321| 		}}
00322| 	}
00323| 
00324| 	// Finally, clear-up all default settings...
00325| 	QStringListIterator keys_iter(keys);
00326| 	while (keys_iter.hasNext())
00327| 		settings.remove(keys_iter.next());
00328| }
00329| 
00330| 
00331| // end of qsynthSetup.cpp
00332| 

(End of file - total 332 lines)
</file>
```
```

```
Tool: bash

**Input:**
```json
{
  "command": "head -100 /home/tebillus/repos/fluidsynth/src/fluidsynth.c",
  "description": "Look at the beginning of fluidsynth main source file"
}
```
**Output:**
```
/* FluidSynth - A Software Synthesizer
 *
 * Copyright (C) 2003  Peter Hanappe and others.
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation; either version 2.1 of
 * the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, see
 * <https://www.gnu.org/licenses/>.
 */

#include "fluid_sys.h"

#if !defined(_WIN32) && !defined(MACINTOSH)
#define _GNU_SOURCE
#endif

#include <getopt.h>

#ifdef SYSTEMD_SUPPORT
#include <systemd/sd-daemon.h>
#endif

#if SDL3_SUPPORT
#include <SDL3/SDL.h>
#define SDL_OK 1
#endif

#if PIPEWIRE_SUPPORT
#include <pipewire/pipewire.h>
#endif

void print_usage(void);
void print_help(fluid_settings_t *settings);
void print_welcome(void);
void print_configure(void);
void fluid_wasapi_device_enumerate(void);

/*
 * the globals
 */
int option_help = 0;		/* set to 1 if "-o help" is specified */


/* Process a command line option -o setting=value, for example: -o synth.polyhony=16 */
int process_o_cmd_line_option(fluid_settings_t *settings, char *optarg)
{
    char *val;
    int hints;
    int ival;

    for(val = optarg; *val != '\0'; val++)
    {
        if(*val == '=')
        {
            *val++ = 0;
            break;
        }
    }

    /* did user request list of settings */
    if(FLUID_STRCMP(optarg, "help") == 0)
    {
        option_help = 1;
        return FLUID_OK;
    }

    if(FLUID_STRCMP(optarg, "") == 0)
    {
        fprintf(stderr, "Invalid -o option (name part is empty)\n");
        return FLUID_FAILED;
    }

    switch(fluid_settings_get_type(settings, optarg))
    {
    case FLUID_NUM_TYPE:
        if(fluid_settings_setnum(settings, optarg, atof(val)) != FLUID_OK)
        {
            fprintf(stderr, "Failed to set floating point parameter '%s'\n", optarg);
            return FLUID_FAILED;
        }

        break;

    case FLUID_INT_TYPE:
        if(fluid_settings_get_hints(settings, optarg, &hints) == FLUID_OK
                && hints & FLUID_HINT_TOGGLED)
        {
            if(FLUID_STRCASECMP(val, "yes") == 0
                    || FLUID_STRCASECMP(val, "true") == 0
                    || FLUID_STRCASECMP(val, "t") == 0)
            {

```
```

---

## Assistant (Plan · minimax-m2.1-free · 11.4s)

```
Tool: grep

**Input:**
```json
{
  "include": "*.c",
  "path": "/home/tebillus/repos/fluidsynth/src",
  "pattern": "audio\\.period-size|audio\\.periods"
}
```
**Output:**
```
Found 50 matches
/home/tebillus/repos/fluidsynth/src/fluidsynth.c:
  Line 549:             if(fluid_settings_setint(settings, "audio.periods", atoi(optarg)) != FLUID_OK)
  Line 792:             if(fluid_settings_setint(settings, "audio.period-size", atoi(optarg)) != FLUID_OK)

/home/tebillus/repos/fluidsynth/src/drivers/fluid_portaudio.c:
  Line 227:     fluid_settings_getint(settings, "audio.period-size", &period_size);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_oss.c:
  Line 137:     fluid_settings_getint(settings, "audio.periods", &periods);
  Line 138:     fluid_settings_getint(settings, "audio.period-size", &period_size);
  Line 310:     fluid_settings_getint(settings, "audio.periods", &periods);
  Line 311:     fluid_settings_getint(settings, "audio.period-size", &period_size);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_sndmgr.c:
  Line 161:     fluid_settings_getint(settings, "audio.period-size", &period_size);
  Line 162:     fluid_settings_getint(settings, "audio.periods", &periods);
  Line 202:     fluid_settings_getint(settings, "audio.period-size", &period_size);
  Line 203:     fluid_settings_getint(settings, "audio.periods", &periods);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_pipewire.c:
  Line 168:     fluid_settings_getint(settings, "audio.period-size", &period_size);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_sdl3.c:
  Line 312:     fluid_settings_getint(settings, "audio.period-size", &period_size);
  Line 324:             FLUID_LOG(FLUID_ERR, "\"audio.period-size\" must be a power of 2 for sdl3");

/home/tebillus/repos/fluidsynth/src/drivers/fluid_wasapi.c:
  Line 86:  *  - If exclusive mode is selected, audio.period-size is used as the periodicity
  Line 88:  *    audio.periods still determines the buffer size, but has no direct impact on
  Line 90:  *    audio.period-size may vary depending on the driver and sample rate.
  Line 91:  *  - In shared mode, audio.period-size is completely ignored. Instead, a value
  Line 94:  *    audio.periods for a larger buffer to fix buffer underruns in case there
  Line 200:     fluid_settings_getint(settings, "audio.periods", &dev->periods);
  Line 201:     fluid_settings_getint(settings, "audio.period-size", &dev->period_size);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_pulse.c:
  Line 105:     fluid_settings_getint(settings, "audio.periods", &periods);
  Line 106:     fluid_settings_getint(settings, "audio.period-size", &period_size);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_waveout.c:
  Line 246:  *  "audio.periods",the number of buffers.
  Line 247:  *  "audio.period-size",the size of one buffer.
  Line 281:     fluid_settings_getint(settings, "audio.periods", &periods);
  Line 282:     fluid_settings_getint(settings, "audio.period-size", &period_size);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_dart.c:
  Line 94:     fluid_settings_getint(settings, "audio.periods", &periods);
  Line 95:     fluid_settings_getint(settings, "audio.period-size", &period_size);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_opensles.c:
  Line 96:     fluid_settings_getint(settings, "audio.period-size", &period_size);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_kai.c:
  Line 85:     fluid_settings_getint(settings, "audio.periods", &periods);
  Line 86:     fluid_settings_getint(settings, "audio.period-size", &period_size);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_dsound.c:
  Line 187:  *  "audio.periods", the number of buffers and
  Line 188:  *  "audio.period-size", the size of each buffer.
  Line 233:     fluid_settings_getint(settings, "audio.periods", &periods);
  Line 234:     fluid_settings_getint(settings, "audio.period-size", &period_size);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_aufile.c:
  Line 75:     fluid_settings_getint(settings, "audio.period-size", &dev->period_size);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_coreaudio.c:
  Line 350:     fluid_settings_getint(settings, "audio.periods", &periods);
  Line 351:     fluid_settings_getint(settings, "audio.period-size", &period_size);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_alsa.c:
  Line 184:     fluid_settings_getint(settings, "audio.periods", &periods);
  Line 185:     fluid_settings_getint(settings, "audio.period-size", &period_size);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_adriver.c:
  Line 233:     fluid_settings_register_int(settings, "audio.period-size", 512, 64, 8192, 0);
  Line 234:     fluid_settings_register_int(settings, "audio.periods", 8, 2, 64, 0);
  Line 236:     fluid_settings_register_int(settings, "audio.period-size", 64, 64, 8192, 0);
  Line 237:     fluid_settings_register_int(settings, "audio.periods", 8, 2, 64, 0);
  Line 239:     fluid_settings_register_int(settings, "audio.period-size", 64, 64, 8192, 0);
  Line 240:     fluid_settings_register_int(settings, "audio.periods", 16, 2, 64, 0);
  Line 349:         fluid_settings_getint(settings, "audio.period-size", &period_size);
  Line 355:             FLUID_LOG(FLUID_WARN, "You have chosen 'audio.period-size' to be %d samples. Given a sample rate of %.1f this results in a latency of %.1f ms, which will cause MIDI events to be poorly quantized (=untimed) in the synthesized audio (also known as the 'drunken-drummer' syndrome). To avoid that, you're strongly advised to increase 'audio.periods' instead, while keeping 'audio.period-size' small enough to make this warning disappear.", period_size, srate, midi_event_latency*1000.0);

/home/tebillus/repos/fluidsynth/src/bindings/fluid_filerenderer.c:
  Line 219:     fluid_settings_getint(synth->settings, "audio.period-size", &dev->period_size);
```
```

```
Tool: bash

**Input:**
```json
{
  "command": "grep -r \"period.size\\|periods\" /home/tebillus/repos/fluidsynth/src/settings/ 2>/dev/null | head -30",
  "description": "Search for period settings in fluidsynth"
}
```
```

```
Tool: glob

**Input:**
```json
{
  "path": "/home/tebillus/repos/fluidsynth",
  "pattern": "**/settings/**"
}
```
**Output:**
```
No files found
```
```

---

## Assistant (Plan · minimax-m2.1-free · 16.7s)

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/fluidsynth/src/drivers/fluid_adriver.c",
  "limit": 50,
  "offset": 220
}
```
**Output:**
```
<file>
00221| static uint8_t fluid_adriver_disable_mask[(FLUID_N_ELEMENTS(fluid_audio_drivers) + 7) / 8] = {0};
00222| 
00223| void fluid_audio_driver_settings(fluid_settings_t *settings)
00224| {
00225|     unsigned int i;
00226|     const char *def_name = NULL;
00227| 
00228|     fluid_settings_register_str(settings, "audio.sample-format", "16bits", 0);
00229|     fluid_settings_add_option(settings, "audio.sample-format", "16bits");
00230|     fluid_settings_add_option(settings, "audio.sample-format", "float");
00231| 
00232| #if defined(_WIN32)
00233|     fluid_settings_register_int(settings, "audio.period-size", 512, 64, 8192, 0);
00234|     fluid_settings_register_int(settings, "audio.periods", 8, 2, 64, 0);
00235| #elif defined(MACOS9)
00236|     fluid_settings_register_int(settings, "audio.period-size", 64, 64, 8192, 0);
00237|     fluid_settings_register_int(settings, "audio.periods", 8, 2, 64, 0);
00238| #else
00239|     fluid_settings_register_int(settings, "audio.period-size", 64, 64, 8192, 0);
00240|     fluid_settings_register_int(settings, "audio.periods", 16, 2, 64, 0);
00241| #endif
00242| 
00243|     fluid_settings_register_int(settings, "audio.realtime-prio",
00244|                                 FLUID_DEFAULT_AUDIO_RT_PRIO, 0, 99, 0);
00245| 
00246|     fluid_settings_register_str(settings, "audio.driver", "", 0);
00247| 
00248|     for(i = 0; i < FLUID_N_ELEMENTS(fluid_audio_drivers) - 1; i++)
00249|     {
00250|         /* Select the default driver */
00251|         if (def_name == NULL)
00252|         {
00253|             def_name = fluid_audio_drivers[i].name;
00254|         }
00255| 
00256|         /* Add the driver to the list of options */
00257|         fluid_settings_add_option(settings, "audio.driver", fluid_audio_drivers[i].name);
00258| 
00259|         if(fluid_audio_drivers[i].settings != NULL &&
00260|                 IS_AUDIO_DRIVER_ENABLED(fluid_adriver_disable_mask, i))
00261|         {
00262|             fluid_audio_drivers[i].settings(settings);
00263|         }
00264|     }
00265| 
00266|     /* Set the default driver, if any */
00267|     if(def_name != NULL)
00268|     {
00269|         fluid_settings_setstr(settings, "audio.driver", def_name);
00270|     }

(File has more lines. Use 'offset' parameter to read beyond line 270)
</file>
```
```

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/src/qsynthMainForm.cpp",
  "limit": 100
}
```
**Output:**
```
<file>
00001| // qsynthMainForm.cpp
00002| //
00003| /****************************************************************************
00004|    Copyright (C) 2003-2025, rncbc aka Rui Nuno Capela. All rights reserved.
00005| 
00006|    This program is free software; you can redistribute it and/or
00007|    modify it under the terms of the GNU General Public License
00008|    as published by the Free Software Foundation; either version 2
00009|    of the License, or (at your option) any later version.
00010| 
00011|    This program is distributed in the hope that it will be useful,
00012|    but WITHOUT ANY WARRANTY; without even the implied warranty of
00013|    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
00014|    GNU General Public License for more details.
00015| 
00016|    You should have received a copy of the GNU General Public License along
00017|    with this program; if not, write to the Free Software Foundation, Inc.,
00018|    51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
00019| 
00020| *****************************************************************************/
00021| 
00022| #include "qsynthAbout.h"
00023| #include "qsynthMainForm.h"
00024| #include "qsynthEngine.h"
00025| #include "qsynthTabBar.h"
00026| 
00027| #ifdef CONFIG_SYSTEM_TRAY
00028| #include "qsynthSystemTray.h"
00029| #endif
00030| 
00031| #include "qsynthAboutForm.h"
00032| #include "qsynthSetupForm.h"
00033| #include "qsynthOptionsForm.h"
00034| #include "qsynthMessagesForm.h"
00035| #include "qsynthChannelsForm.h"
00036| 
00037| #include "qsynthDialClassicStyle.h"
00038| #include "qsynthDialVokiStyle.h"
00039| #include "qsynthDialPeppinoStyle.h"
00040| #include "qsynthDialSkulptureStyle.h"
00041| 
00042| #include <QApplication>
00043| #include <QSocketNotifier>
00044| #include <QMessageBox>
00045| #include <QSettings>
00046| #include <QDateTime>
00047| #include <QTimer>
00048| #include <QMenu>
00049| #include <QUrl>
00050| 
00051| #include <QCloseEvent>
00052| #include <QContextMenuEvent>
00053| #include <QDragEnterEvent>
00054| #include <QDropEvent>
00055| 
00056| #include <QSessionManager>
00057| 
00058| #include <QElapsedTimer>
00059| 
00060| #if QT_VERSION >= QT_VERSION_CHECK(5, 0, 0)
00061| #include <QMimeData>
00062| #endif
00063| 
00064| #if QT_VERSION < QT_VERSION_CHECK(4, 5, 0)
00065| namespace Qt {
00066| const WindowFlags WindowCloseButtonHint = WindowFlags(0x08000000);
00067| }
00068| #endif
00069| 
00070| 
00071| // Timer constant stuff.
00072| #define QSYNTH_TIMER_MSECS  100
00073| #define QSYNTH_DELAY_MSECS  300
00074| 
00075| // Scale factors.
00076| #define QSYNTH_MASTER_GAIN_SCALE    100.0f
00077| 
00078| #define QSYNTH_REVERB_ROOM_SCALE    100.0f
00079| #define QSYNTH_REVERB_DAMP_SCALE    100.0f
00080| #define QSYNTH_REVERB_WIDTH_SCALE   100.0f
00081| #define QSYNTH_REVERB_LEVEL_SCALE   100.0f
00082| 
00083| #define QSYNTH_CHORUS_NR_SCALE      1.0f
00084| #define QSYNTH_CHORUS_LEVEL_SCALE   100.0f
00085| #define QSYNTH_CHORUS_SPEED_SCALE   100.0f
00086| #define QSYNTH_CHORUS_DEPTH_SCALE   10.0f
00087| 
00088| #if defined(Q_OS_WINDOWS)
00089| #undef HAVE_SIGNAL_H
00090| #else
00091| #include <unistd.h>
00092| #include <fcntl.h>
00093| // Notification pipe descriptors
00094| #define QSYNTH_FDNIL     -1
00095| #define QSYNTH_FDREAD     0
00096| #define QSYNTH_FDWRITE    1
00097| static int g_fdStdout[2] = { QSYNTH_FDNIL, QSYNTH_FDNIL };
00098| #endif
00099| 
00100| 

(File has more lines. Use 'offset' parameter to read beyond line 100)
</file>
```
```

---

## Assistant (Plan · minimax-m2.1-free · 15.8s)

```
Tool: grep

**Input:**
```json
{
  "include": "*.c",
  "path": "/home/tebillus/repos/fluidsynth/src",
  "pattern": "audio\\.jack"
}
```
**Output:**
```
Found 10 matches
/home/tebillus/repos/fluidsynth/src/fluidsynth.c:
  Line 621:             fluid_settings_setint(settings, "audio.jack.autoconnect", 1);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_jack.c:
  Line 103:     fluid_settings_register_str(settings, "audio.jack.id", "fluidsynth", 0);
  Line 104:     fluid_settings_register_int(settings, "audio.jack.multi", 0, 0, 1, FLUID_HINT_TOGGLED);
  Line 105:     fluid_settings_register_int(settings, "audio.jack.autoconnect", 0, 0, 1, FLUID_HINT_TOGGLED);
  Line 106:     fluid_settings_register_str(settings, "audio.jack.server", "", 0);
  Line 153:     if(fluid_settings_dupstr(settings, isaudio ? "audio.jack.server"          /* ++ alloc server name */
  Line 211:     fluid_settings_dupstr(settings, isaudio ? "audio.jack.id"    /* ++ alloc client name */
  Line 356:     fluid_settings_getint(settings, "audio.jack.multi", &multi);
  Line 595:     fluid_settings_getint(settings, "audio.jack.autoconnect", &autoconnect);
  Line 737:     if(audio_driver->callback == NULL && audio_driver->num_output_ports == 1 && audio_driver->num_fx_ports == 0)  /* i.e. audio.jack.multi=no */
```
```

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/src/qsynthMainForm.ui",
  "limit": 200
}
```
**Output:**
```
<file>
00001| <?xml version="1.0" encoding="UTF-8"?>
00002| <ui version="4.0">
00003|  <author>rncbc aka Rui Nuno Capela</author>
00004|  <comment>qsynth - A fluidsynth Qt GUI Interface.
00005| 
00006|    Copyright (C) 2003-2025, rncbc aka Rui Nuno Capela. All rights reserved.
00007| 
00008|    This program is free software; you can redistribute it and/or
00009|    modify it under the terms of the GNU General Public License
00010|    as published by the Free Software Foundation; either version 2
00011|    of the License, or (at your option) any later version.
00012| 
00013|    This program is distributed in the hope that it will be useful,
00014|    but WITHOUT ANY WARRANTY; without even the implied warranty of
00015|    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
00016|    GNU General Public License for more details.
00017| 
00018|    You should have received a copy of the GNU General Public License along
00019|    with this program; if not, write to the Free Software Foundation, Inc.,
00020|    51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
00021| 
00022|  </comment>
00023|  <class>qsynthMainForm</class>
00024|  <widget class="QWidget" name="qsynthMainForm">
00025|   <property name="geometry">
00026|    <rect>
00027|     <x>0</x>
00028|     <y>0</y>
00029|     <width>749</width>
00030|     <height>192</height>
00031|    </rect>
00032|   </property>
00033|   <property name="windowIcon">
00034|    <iconset resource="qsynth.qrc">:/images/qsynth.svg</iconset>
00035|   </property>
00036|   <layout class="QGridLayout">
00037|    <item row="0" column="0" rowspan="3">
00038|     <widget class="QGroupBox" name="GainGroupBox">
00039|      <property name="font">
00040|       <font>
00041|        <weight>75</weight>
00042|        <bold>true</bold>
00043|       </font>
00044|      </property>
00045|      <property name="title">
00046|       <string>Master</string>
00047|      </property>
00048|      <layout class="QVBoxLayout">
00049|       <property name="spacing">
00050|        <number>4</number>
00051|       </property>
00052|       <property name="margin">
00053|        <number>4</number>
00054|       </property>
00055|       <item>
00056|        <widget class="QLabel" name="GainTextLabel">
00057|         <property name="font">
00058|          <font>
00059|           <weight>50</weight>
00060|           <bold>false</bold>
00061|          </font>
00062|         </property>
00063|         <property name="text">
00064|          <string>&amp;Gain</string>
00065|         </property>
00066|         <property name="alignment">
00067|          <set>Qt::AlignCenter</set>
00068|         </property>
00069|         <property name="wordWrap">
00070|          <bool>false</bool>
00071|         </property>
00072|         <property name="buddy">
00073|          <cstring>GainSpinBox</cstring>
00074|         </property>
00075|        </widget>
00076|       </item>
00077|       <item>
00078|        <widget class="qsynthKnob" name="GainDial">
00079|         <property name="font">
00080|          <font>
00081|           <weight>50</weight>
00082|           <bold>false</bold>
00083|          </font>
00084|         </property>
00085|         <property name="toolTip">
00086|          <string>Master Gain</string>
00087|         </property>
00088|         <property name="maximum">
00089|          <number>1000</number>
00090|         </property>
00091|         <property name="orientation">
00092|          <enum>Qt::Horizontal</enum>
00093|         </property>
00094|         <property name="notchTarget">
00095|          <double>20.0</double>
00096|         </property>
00097|         <property name="notchesVisible">
00098|          <bool>true</bool>
00099|         </property>
00100|        </widget>
00101|       </item>
00102|       <item>
00103|        <widget class="QSpinBox" name="GainSpinBox">
00104|         <property name="font">
00105|          <font>
00106|           <weight>50</weight>
00107|           <bold>false</bold>
00108|          </font>
00109|         </property>
00110|         <property name="toolTip">
00111|          <string>Master Gain</string>
00112|         </property>
00113|         <property name="alignment">
00114|          <set>Qt::AlignHCenter</set>
00115|         </property>
00116|         <property name="maximum">
00117|          <number>1000</number>
00118|         </property>
00119|        </widget>
00120|       </item>
00121|      </layout>
00122|     </widget>
00123|    </item>
00124|    <item row="0" column="1">
00125|     <widget class="QPushButton" name="RestartPushButton">
00126|      <property name="toolTip">
00127|       <string>Complete engine restart</string>
00128|      </property>
00129|      <property name="text">
00130|       <string>Re&amp;start</string>
00131|      </property>
00132|      <property name="icon">
00133|       <iconset resource="qsynth.qrc">:/images/restart1.png</iconset>
00134|      </property>
00135|     </widget>
00136|    </item>
00137|    <item row="0" column="2" rowspan="4">
00138|     <widget class="QGroupBox" name="ReverbGroupBox">
00139|      <property name="font">
00140|       <font>
00141|        <weight>75</weight>
00142|        <bold>true</bold>
00143|       </font>
00144|      </property>
00145|      <property name="title">
00146|       <string>Reverb</string>
00147|      </property>
00148|      <layout class="QGridLayout">
00149|       <property name="margin">
00150|        <number>4</number>
00151|       </property>
00152|       <property name="spacing">
00153|        <number>4</number>
00154|       </property>
00155|       <item row="3" column="0" colspan="4">
00156|        <widget class="QCheckBox" name="ReverbActiveCheckBox">
00157|         <property name="minimumSize">
00158|          <size>
00159|           <width>0</width>
00160|           <height>20</height>
00161|          </size>
00162|         </property>
00163|         <property name="font">
00164|          <font>
00165|           <weight>50</weight>
00166|           <bold>false</bold>
00167|          </font>
00168|         </property>
00169|         <property name="toolTip">
00170|          <string>Reverb effect activation</string>
00171|         </property>
00172|         <property name="text">
00173|          <string>Ac&amp;tive</string>
00174|         </property>
00175|        </widget>
00176|       </item>
00177|       <item row="2" column="3">
00178|        <widget class="QSpinBox" name="ReverbLevelSpinBox">
00179|         <property name="font">
00180|          <font>
00181|           <weight>50</weight>
00182|           <bold>false</bold>
00183|          </font>
00184|         </property>
00185|         <property name="toolTip">
00186|          <string>Reverb Level</string>
00187|         </property>
00188|         <property name="alignment">
00189|          <set>Qt::AlignHCenter</set>
00190|         </property>
00191|         <property name="maximum">
00192|          <number>100</number>
00193|         </property>
00194|        </widget>
00195|       </item>
00196|       <item row="1" column="3">
00197|        <widget class="qsynthKnob" name="ReverbLevelDial">
00198|         <property name="font">
00199|          <font>
00200|           <weight>50</weight>

(File has more lines. Use 'offset' parameter to read beyond line 200)
</file>
```
```

---

## Assistant (Plan · minimax-m2.1-free · 5.4s)

```
Tool: grep

**Input:**
```json
{
  "include": "*.c",
  "path": "/home/tebillus/repos/fluidsynth/src",
  "pattern": "realtime-pri|FLUID_DEFAULT_AUDIO_RT_PRIO"
}
```
**Output:**
```
Found 13 matches
/home/tebillus/repos/fluidsynth/src/synth/fluid_synth.c:
  Line 891:         fluid_settings_getint(synth->settings, "audio.realtime-prio", &prio_level);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_oss.c:
  Line 140:     fluid_settings_getint(settings, "audio.realtime-prio", &realtime_prio);
  Line 313:     fluid_settings_getint(settings, "audio.realtime-prio", &realtime_prio);
  Line 657:     fluid_settings_getint(settings, "midi.realtime-prio", &realtime_prio);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_pulse.c:
  Line 111:     fluid_settings_getint(settings, "audio.realtime-prio", &realtime_prio);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_pipewire.c:
  Line 169:     fluid_settings_getint(settings, "audio.realtime-prio", &realtime_prio);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_mdriver.c:
  Line 106:     fluid_settings_register_int(settings, "midi.realtime-prio",

/home/tebillus/repos/fluidsynth/src/drivers/fluid_opensles.c:
  Line 98:     fluid_settings_getint(settings, "audio.realtime-prio", &realtime_prio);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_adriver.c:
  Line 243:     fluid_settings_register_int(settings, "audio.realtime-prio",
  Line 244:                                 FLUID_DEFAULT_AUDIO_RT_PRIO, 0, 99, 0);

/home/tebillus/repos/fluidsynth/src/drivers/fluid_alsa.c:
  Line 188:     fluid_settings_getint(settings, "audio.realtime-prio", &realtime_prio);
  Line 771:     fluid_settings_getint(settings, "midi.realtime-prio", &realtime_prio);
  Line 1117:     fluid_settings_getint(settings, "midi.realtime-prio", &realtime_prio);
```
```

```
Tool: bash

**Input:**
```json
{
  "command": "grep -n \"FLUID_DEFAULT_AUDIO_RT_PRIO\" /home/tebillus/repos/fluidsynth/src/*.h 2>/dev/null | head -10",
  "description": "Find the default RT priority value"
}
```
```

---

## Assistant (Plan · minimax-m2.1-free · 3.6s)

```
Tool: bash

**Input:**
```json
{
  "command": "grep -rn \"FLUID_DEFAULT_AUDIO_RT_PRIO\" /home/tebillus/repos/fluidsynth/src/ --include=\"*.h\" | head -5",
  "description": "Find FLUID_DEFAULT_AUDIO_RT_PRIO definition"
}
```
**Output:**
```
/home/tebillus/repos/fluidsynth/src/utils/fluidsynth_priv.h:133:#define FLUID_DEFAULT_AUDIO_RT_PRIO  60         /**< Default setting for audio.realtime-prio */

```
```

---

## Assistant (Plan · minimax-m2.1-free · 10.1s)

Based on my investigation, the key difference is in the **audio buffer settings**.

## Default Audio Buffer Settings

**FluidSynth** (from `src/drivers/fluid_adriver.c:232-241`):
- Linux: `period-size=64`, `periods=16` (1024 samples total)
- Windows: `period-size=512`, `periods=8` (4096 samples total)

**Qsynth** (from `src/qsynthOptions.cpp:800-806`):
- Linux: `period-size=64`, `periods=2` (128 samples total)
- Windows: `period-size=512`, `periods=8` (4096 samples total)

## Latency Calculation

At 44100 Hz sample rate:
- **FluidSynth**: (1024/44100) × 1000 ≈ **23.2 ms**
- **Qsynth**: (128/44100) × 1000 ≈ **2.9 ms**

This is approximately **8x lower latency** with qsynth on Linux, which explains your experience.

## Why the Difference?

The critical difference is the **number of periods** (buffers). FluidSynth defaults to 16 periods for stability, while qsynth uses only 2. Fewer periods means less total buffering and therefore lower latency, though with a tradeoff of potentially more audio dropouts if the system can't keep up.

When using JACK, both inherit JACK's buffer size settings, but the internal FluidSynth buffering still adds latency on top of that. Qsynth's GUI also makes it easy to fine-tune these settings for your specific hardware.

---

## User

they both use jack to handle midi? what is jack and where can a repo of it be found?

---

## Assistant (Plan · minimax-m2.1-free · 10.4s)

```
Tool: websearch

**Input:**
```json
{
  "numResults": 5,
  "query": "JACK Audio Connection Kit official repository github"
}
```
**Output:**
```
Title: JACK Audio Connection Kit - GitHub
Author: 
URL: https://github.com/jackaudio
Text: [Skip to content] 

You signed in with another tab or window. Reload to refresh your session.You signed out in another tab or window. Reload to refresh your session.You switched accounts on another tab or window. Reload to refresh your session.Dismiss alert

## Popular repositories Loading

1. [jack2] jack2Public



jack2 codebase



C++ [2.4k] [388] 

2. [jackaudio.github.com] jackaudio.github.comPublic



jackaudio's Website and Wiki hosted at github



HTML [476] [79] 

3. [jack1] jack1Public



jack1 codebase



C [259] [69] 

4. [jack2-releases] jack2-releasesPublic



JACK2 binary releases



Shell [105] [12] 

5. [new-session-manager] new-session-managerPublic



Assists music production by grouping standalone programs into sessions. Community version of "Non Session Manager".



C++ [87] [12] 

6. [example-clients] example-clientsPublic archive



JACK example clients



C [72] [23] 


### Repositories

Loading

Type

AllPublicSourcesForksArchivedMirrorsTemplates

Language

AllCC++HTMLPythonShell

Sort

Last updatedNameStars

Showing 10 of 13 repositories

- [jack2] Public

jack2 codebase




[**Uh oh!**] 

[There was an error while loading.] Please reload this page.


jackaudio/jack2’s past year of commit activity



C++ [2,362] GPL-2.0
[388] [327] [(3 issues need help)] [37] Updated Aug 1, 2025

- [jackaudio.github.com] Public

jackaudio's Website and Wiki hosted at github



jackaudio/jackaudio.github.com’s past year of commit activity



HTML [476] [79] [36] [5] Updated Apr 1, 2025

- [jack1] Public

jack1 codebase




[**Uh oh!**] 

[There was an error while loading.] Please reload this page.


jackaudio/jack1’s past year of commit activity



C [259] [69] [28] [7] Updated Sep 3, 2024

- [jack-example-tools] Public

Official examples and tools from the JACK project



jackaudio/jack-example-tools’s past year of commit activity



C [48] GPL-2.0
[18] [7] [9] Upda

Title: jackaudio repositories - GitHub
URL: https://github.com/orgs/jackaudio/repositories
Text: jackaudio repositories ·GitHub
[Skip to content] 
## Navigation Menu
Toggle navigation
[] 
[Sign in] 
Appearance settings
[jackaudio] 
Search or jump to...
# Search code, repositories, users, issues, pull requests...
 
Search
Clear
[Search syntax tips] 
# Provide feedback
 
We read every piece of feedback, and take your input very seriously.
Include my email address so I can be contacted
CancelSubmit feedback
# Saved searches
## Use saved searches to filter your results more quickly
 
Name
Query
To see all available qualifiers, see our[documentation].
CancelCreate saved search
[Sign in] 
[Sign up] 
Appearance settings
Resetting focus
You signed in with another tab or window.[Reload] to refresh your session.You signed out in another tab or window.[Reload] to refresh your session.You switched accounts on another tab or window.[Reload] to refresh your session.Dismiss alert
{{ message }}
# [![@jackaudio] JACK Audio Connection Kit] 
# All
Change the repository type filter
# All
Search repositories
Search
## Repositories list
## 13 repositories
Last pushed
* Comfortable display density
* Compact display density
* ### [jack2] 
Public
[
] 
jackaudio/jack2’s past year of commit activity
jack2 codebase
C++
•GNU General Public License v2.0
•[390] •[2.4k] •[329] •[37] •UpdatedJan 7, 2026Jan 7, 2026
* ### [jackaudio.github.com] 
Public
jackaudio's Website and Wiki hosted at github
HTML
•[80] •[479] •[36] •[5] •UpdatedApr 1, 2025Apr 1, 2025
* ### [jack1] 
Public
[
] 
jackaudio/jack1’s past year of commit activity
jack1 codebase
C
•Other
•[68] •[261] •[28] •[7] •UpdatedSep 3, 2024Sep 3, 2024
* ### [jack-example-tools] 
Public
Official examples and tools from the JACK project
C
•GNU General Public License v2.0
•[18] •[48] •[7] •[9] •UpdatedJul 7, 2024Jul 7, 2024
* ### [a2jmidid] 
Public
[
] 
jackaudio/a2jmidid’s past year of commit activity
ALSA sequencer to JACK MIDI bridging (for ja

Title: GitHub - jackaudio/jack1: jack1 codebase
Author: jackaudio
Published Date: 2012-02-02T17:34:09.000Z
URL: https://github.com/jackaudio/jack1
Text: [Skip to content] 

You signed in with another tab or window. [Reload] to refresh your session.You signed out in another tab or window. [Reload] to refresh your session.You switched accounts on another tab or window. [Reload] to refresh your session.Dismiss alert

{{ message }}

[jackaudio] / **[jack1] ** Public

- [Notifications] You must be signed in to change notification settings
- [Fork\
71] 
- [Star\
250] 


jack1 codebase

### License

Unknown and 2 other licenses found

### Licenses found

[Unknown\
\
COPYING] [GPL-2.0\
\
COPYING.GPL] [LGPL-2.1\
\
COPYING.LGPL] 

[250\
stars] [71\
forks] [Branches] [Tags] [Activity] 

[Star] 

[Notifications] You must be signed in to change notification settings

# jackaudio/jack1

This commit does not belong to any branch on this repository, and may belong to a fork outside of the repository.

master

[Branches] [Tags] 

Go to file

Code

## Folders and files

| Name | Name | Last commit message | Last commit date |
| --- | --- | --- | --- |
| ## Latest commit ## History [1,820 Commits] |
| [.github/workflows] | [.github/workflows] | | |
| [config] | [config] | | |
| [doc] | [doc] | | |
| [drivers] | [drivers] | | |
| [include] | [include] | | |
| [jack @ 2bfa506] | [jack @ 2bfa506] | | |
| [jackd] | [jackd] | | |
| [libjack] | [libjack] | | |
| [man] | [man] | | |
| [python] | [python] | | |
| [.gitattributes] | [.gitattributes] | | |
| [.gitignore] | [.gitignore] | | |
| [.gitmodules] | [.gitmodules] | | |
| [AUTHORS] | [AUTHORS] | | |
| [BUILDING-FOR-LINUX-2.4-KERNEL] | [BUILDING-FOR-LINUX-2.4-KERNEL] | | |
| [COPYING] | [COPYING] | | |
| [COPYING.GPL] | [COPYING.GPL] | | |
| [COPYING.LGPL] | [COPYING.LGPL] | | |
| [Makefile.am] | [Makefile.am] | | |
| [README.developers] | [README.developers] | | |
| [README.md] | [README.md] | | |
| [TODO] | [TODO] | | |
| [acinclude

Title: Search code, repositories, users, issues, pull requests...
Author: jackaudio
Published Date: 2012-02-02T00:00:00.000Z
URL: https://github.com/jackaudio/jack2
Text: [Skip to content] 

You signed in with another tab or window. Reload to refresh your session.You signed out in another tab or window. Reload to refresh your session.You switched accounts on another tab or window. Reload to refresh your session.Dismiss alert

[jackaudio] / **[jack2] ** Public

- [Notifications] You must be signed in to change notification settings
- [Fork\
384] 
- [Star\
2.3k] 


jack2 codebase

### License

[GPL-2.0 license] 

[2.3k\
stars] [384\
forks] [Branches] [Tags] [Activity] 

[Star] 

[Notifications] You must be signed in to change notification settings

# jackaudio/jack2

develop

[Branches] [Tags] 

Go to file

Code

Open more actions menu

## Folders and files

| Name | Name | Last commit message | Last commit date |
| --- | --- | --- | --- |
| ## Latest commit ## History [4,086 Commits] |
| [.github] | [.github] |
| [android] | [android] |
| [autooptions] | [autooptions] |
| [common] | [common] |
| [compat] | [compat] |
| [dbus] | [dbus] |
| [freebsd] | [freebsd] |
| [linux] | [linux] |
| [macosx] | [macosx] |
| [man] | [man] |
| [posix] | [posix] |
| [solaris] | [solaris] |
| [systemd] | [systemd] |
| [tests] | [tests] |
| [waflib] | [waflib] |
| [windows] | [windows] |
| [.cirrus.yml] | [.cirrus.yml] |
| [.flake8] | [.flake8] |
| [.gitignore] | [.gitignore] |
| [.wafupdaterc] | [.wafupdaterc] |
| [AUTHORS.rst] | [AUTHORS.rst] |
| [COPYING] | [COPYING] |
| [ChangeLog.rst] | [ChangeLog.rst] |
| [README.rst] | [README.rst] |
| [README\_NETJACK2] | [README\_NETJACK2] |
| [doxyfile.in] | [doxyfile.in] |
| [jack.pc.in] | [jack.pc.in] |
| [waf] | [waf] |
| [waflib-macos-mods.patch] | [waflib-macos-mods.patch] |
| [wscript] | [wscript] |
| View all files |

## Repository files navigation

# [JACK2] 

JACK2 aka jackdmp is a C++ version of the JACK low-latency audio server fo

Title: GitHub - jackaudio/jack-example-tools: Official examples and tools from the JACK project
Author: jackaudio
Published Date: 2021-10-03T13:53:51.000Z
URL: https://github.com/jackaudio/jack-example-tools
Text: [Skip to content] 

You signed in with another tab or window. [Reload] to refresh your session.You signed out in another tab or window. [Reload] to refresh your session.You switched accounts on another tab or window. [Reload] to refresh your session.Dismiss alert

{{ message }}

[jackaudio] / **[jack-example-tools] ** Public

- [Notifications] You must be signed in to change notification settings
- [Fork\
13] 
- [Star\
34] 


Official examples and tools from the JACK project

### License

[GPL-2.0 license] 

[34\
stars] [13\
forks] [Branches] [Tags] [Activity] 

[Star] 

[Notifications] You must be signed in to change notification settings

# jackaudio/jack-example-tools

This commit does not belong to any branch on this repository, and may belong to a fork outside of the repository.

main

[Branches] [Tags] 

Go to file

Code

## Folders and files

| Name | Name | Last commit message | Last commit date |
| --- | --- | --- | --- |
| ## Latest commit ## History [689 Commits] |
| [.github/workflows] | [.github/workflows] | | |
| [common] | [common] | | |
| [example-clients] | [example-clients] | | |
| [man] | [man] | | |
| [scripts] | [scripts] | | |
| [tools] | [tools] | | |
| [.cirrus.yml] | [.cirrus.yml] | | |
| [.gitignore] | [.gitignore] | | |
| [CHANGELOG.md] | [CHANGELOG.md] | | |
| [CONTRIBUTING.md] | [CONTRIBUTING.md] | | |
| [LICENSE] | [LICENSE] | | |
| [README.md] | [README.md] | | |
| [meson.build] | [meson.build] | | |
| [meson\_options.txt] | [meson\_options.txt] | | |
| View all files |

## Repository files navigation

# JACK example tools

This repository holds the official JACK example clients and tools, which have
been tracked in the
[example-clients] and
[tools] repositories in the past.

## Dependencies

The project requires the follow


```
```

---

## Assistant (Plan · minimax-m2.1-free · 9.1s)

## What is JACK?

**JACK (JACK Audio Connection Kit)** is a professional-grade sound server for Linux and other platforms. It provides:

- **Low-latency audio** between applications
- **MIDI handling** - connects MIDI devices to software synthesizers
- **Application routing** - patch cables between audio programs virtually
- **Sample-accurate timing** - critical for music production

Both FluidSynth and Qsynth can use JACK as their audio/MIDI backend. When you select JACK as the driver, MIDI input flows through JACK's MIDI subsystem.

## JACK Repositories

**Official GitHub organization:** https://github.com/jackaudio

| Repository | Description |
|------------|-------------|
| [jack2](https://github.com/jackaudio/jack2) | Modern C++ implementation (jackdmp) - recommended |
| [jack1](https://github.com/jackaudio/jack1) | Original C implementation |
| [jack-example-tools](https://github.com/jackaudio/jack-example-tools) | Official clients and tools |

**jack2** is the actively maintained version (~2.4k stars) with recent commits. It supports Linux, macOS, and Windows.

## How It Relates to Your MIDI Latency

When using JACK:
- JACK handles MIDI input with low latency
- FluidSynth/Qsynth read MIDI from JACK's buffers
- The audio buffer settings we discussed add additional latency on top of JACK's buffers
- Qsynth's default of 2 periods vs FluidSynth's 16 means less total buffering

---

## User

suppose i wanted to make a program that mapped onto my midi keyboard and gave it the ability to handle samples, looping and audio recording over the commandline or a simple gui (raylib). a simplified version of fluidsynth or qsynth in terms of code with the lower lantency of qsynth. what would a rough version of this look like in regards to code? you'd waant to make the program as modular as possible btw

---

## Assistant (Plan · minimax-m2.1-free · 18.0s)

This is a great project. Before presenting a detailed plan, I have a few clarifying questions:

## Questions

1. **Audio backend preference?** JACK provides the best latency, but ALSA is simpler for Linux. Should I support both or prioritize one?

2. **Sample triggering approach?**
   - **Polyphonic**: Each key triggers a sample independently (like a sampler)
   - **Monophonic/One-shot**: One sample at a time (like a drum pad)

3. **Looping requirements?**
   - **Simple loop**: Loop entire sample infinitely
   - **Region-based**: Define loop start/end points per sample
   - **Beat-synced**: Loop to tempo (more complex)

4. **Recording source?**
   - **Microphone input**: Record external audio
   - **Internal recording**: Record what the program plays

5. **Platform target?** Linux only, or cross-platform (macOS/Windows)?

6. **Raylib UI complexity?** Immediate mode (simple, stateless) or retained mode (widgets, more code)?

## Rough Architecture (for discussion)

```
┌─────────────────────────────────────────────────┐
│                    MAIN LOOP                     │
├─────────────────────────────────────────────────┤
│  midi_input → sample_trigger → audio_output     │
│       ↓              ↓              ↓           │
│  midi_handler    scheduler      recorder       │
│       ↓              ↓              ↓           │
│  midi_parser    sample_player   wav_writer     │
└─────────────────────────────────────────────────┘
        ↓                    ↓
   config/gui            raylib_window
```

Would you like me to proceed with assumptions, or wait for your answers?

---

## User

well, it more maps soundfonts, samples and soundfonts can be interchangeable

---

## Assistant (Plan · minimax-m2.1-free · 15.7s)

Got it - a **sampler workstation** that treats SoundFonts and individual samples as interchangeable assets. That clarifies things significantly.

## Quick Clarifications

1. **Sample triggering mode**: Polyphonic (multiple notes at once) is implied by "soundfont-like", yes?

2. **Pitch handling for samples**:
   - **Auto-detect pitch**: User loads a sample, program analyzes/guesses the fundamental frequency
   - **Manual mapping**: User specifies which MIDI note triggers which sample
   - **SoundFont-preserved**: If loading from SF2, use embedded pitch information

3. **Recording workflow**:
   - Record sample → assign to key (most intuitive)
   - Record internally → just capture output

4. **CLI vs Raylib**: Prioritize one, or build both as the same core with different frontends?

5. **Looping**: Should loop points be:
   - **Per-sample**: Each sample has its own loop start/end
   - **Global**: All samples share the same loop behavior

Once you clarify these 2-3 points, I can present a detailed modular architecture with specific code structure and component breakdown.

---

