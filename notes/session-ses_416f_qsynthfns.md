# qsynth main functionalities and key code locations

**Session ID:** ses_416fe66a3ffedHHCjgnJ5wocl8
**Created:** 1/22/2026, 10:59:14 PM
**Updated:** 1/22/2026, 11:01:30 PM

---

## User

what are the main functionalities of qsynth, and how in the code does it do them? provide the key funtions and their line numbers to look at

---

## Assistant (Plan · minimax-m2.1-free · 82.7s)

I'll explore the qsynth codebase to understand its main functionalities and locate the key functions.

```
Tool: task

**Input:**
```json
{
  "description": "Explore qsynth codebase structure",
  "prompt": "Explore the qsynth codebase to understand:\n1. What qsynth does (its main purpose)\n2. The directory structure and key files\n3. Main source files and their purposes\n\nProvide a comprehensive overview of the codebase structure including:\n- What kind of application this is\n- Main source directories and their contents\n- Key entry points\n- README or documentation if available\n\nBe thorough - check multiple locations and files to build a complete picture.",
  "subagent_type": "explore"
}
```
**Output:**
```
Now I have a complete picture. Let me provide a comprehensive overview of the qsynth codebase.

---

## Comprehensive Qsynth Codebase Overview

### 1. What Qsynth Does (Main Purpose)

**Qsynth** is a Qt-based GUI front-end application for **FluidSynth**, a command-line software synthesizer based on the SoundFont 2 specification. It provides a graphical user interface to control and manage the FluidSynth synthesizer, allowing users to:

- Load and manage SoundFont files (.sf2)
- Configure MIDI and audio settings (JACK, ALSA, PulseAudio, CoreAudio, Wasapi)
- Control synthesis parameters (reverb, chorus, gain)
- View and manage MIDI channels and presets
- Use system tray integration
- Support multiple concurrent synthesizer engines
- Apply custom visual themes and knob styles

**Website:** https://qsynth.sourceforge.io  
**License:** GNU General Public License (GPL)  
**Current Version:** 1.0.3

---

### 2. Directory Structure

```
/home/tebillus/repos/qsynth/
├── CMakeLists.txt              # Main CMake configuration
├── README                      # Project README
├── LICENSE                     # GPL license
├── ChangeLog                   # Version history
├── TRANSLATORS                 # Translation credits
├── cmake/                      # CMake utility modules
│   ├── DeploymentUtils.cmake
│   └── TranslationUtils.cmake
├── src/                        # Main source directory
│   ├── *.h / *.cpp            # Core source files
│   ├── *.ui                   # Qt Designer UI files
│   ├── *.qrc                  # Qt resource files
│   ├── CMakeLists.txt         # Source CMake configuration
│   ├── config.h.cmake         # Configuration header template
│   ├── images/                # Icons and images
│   ├── palette/               # Color theme configurations
│   ├── translations/          # Translation files (.ts)
│   ├── appdata/               # Desktop/app metadata files
│   ├── man1/                  # Manual pages
│   ├── macOS/                 # macOS-specific files
│   └── win32/                 # Windows-specific files
├── debian/                    # Debian packaging files
├── rpm/                       # RPM spec file
└── .git/                      # Git repository
```

---

### 3. Main Source Files and Their Purposes

#### Core Application Files

| File | Purpose |
|------|---------|
| **qsynth.h / qsynth.cpp** | Main application class (`qsynthApplication`) - handles application initialization, single-instance support, translations, and PipeWire initialization |
| **qsynthMainForm.h / qsynthMainForm.cpp** | Main window form - the primary UI containing tabbed engine views, control knobs, menus |
| **qsynthOptions.h / qsynthOptions.cpp** | Application settings and command-line argument parsing, stores user preferences |

#### Engine & Setup Management

| File | Purpose |
|------|---------|
| **qsynthEngine.h / qsynthEngine.cpp** | Wrapper class for FluidSynth engine - manages synth, audio driver, MIDI router, MIDI driver, and player |
| **qsynthSetup.h / qsynthSetup.cpp** | Configuration class holding all FluidSynth settings (audio/MIDI drivers, reverb, chorus, polyphony, etc.) |

#### UI Components

| File | Purpose |
|------|---------|
| **qsynthSetupForm.h / qsynthSetupForm.cpp** | Setup dialog for configuring synthesizer engines, SoundFont loading, audio/MIDI options |
| **qsynthOptionsForm.h / qsynthOptionsForm.cpp** | Options dialog for application preferences (appearance, system tray, messages, etc.) |
| **qsynthChannelsForm.h / qsynthChannelsForm.cpp** | MIDI channels view showing all 16 channels with bank/program/preset information |
| **qsynthMessagesForm.h / qsynthMessagesForm.cpp** | Messages/log output window |
| **qsynthAboutForm.h / qsynthAboutForm.cpp** | About dialog with version and credits |
| **qsynthPresetForm.h / qsynthPresetForm.cpp** | Preset browser and selection dialog |
| **qsynthPaletteForm.h / qsynthPaletteForm.cpp** | Color theme palette configuration |
| **qsynthSystemTray.h / qsynthSystemTray.cpp** | System tray icon implementation |

#### Custom Widgets

| File | Purpose |
|------|---------|
| **qsynthKnob.h / qsynthKnob.cpp** | Custom rotary knob widget with multiple dial modes (angular, linear) |
| **qsynthMeter.h / qsynthMeter.cpp** | Audio output level meter (pseudo-stereo) |
| **qsynthTabBar.h / qsynthTabBar.cpp** | Custom tab bar with context menu support |
| **qsynthChannels.h / qsynthChannels.cpp** | Custom tree widget item for channel display |

#### Visual Style Plugins (Knob Styles)

| File | Purpose |
|------|---------|
| **qsynthDialClassicStyle.h / qsynthDialClassicStyle.cpp** | Classic knob style |
| **qsynthDialVokiStyle.h / qsynthDialVokiStyle.cpp** | Vokimon-style knob |
| **qsynthDialPeppinoStyle.h / qsynthDialPeppinoStyle.cpp** | Peppino-style knob |
| **qsynthDialSkulptureStyle.h / qsynthDialSkulptureStyle.cpp** | Skulpture-style knob |

#### UI Resources

| File | Purpose |
|------|---------|
| **qsynth.qrc** | Qt resource file embedding all icons into the binary |
| **\*.ui files** | Qt Designer forms generated with `uic` (8 main dialogs) |

---

### 4. Key Entry Points

**Main Entry Point:** `src/qsynth.cpp` - `main()` function

```cpp
int main(int argc, char **argv)
{
    // 1. Initialize PipeWire (if enabled)
    // 2. Setup signal handlers for crash debugging
    // 3. Create qsynthApplication instance
    // 4. Load translations
    // 5. Parse command-line arguments
    // 6. Check for existing instance (single-instance support)
    // 7. Setup custom styles and color themes
    // 8. Create and show main window (qsynthMainForm)
    // 9. Start event loop (app.exec())
}
```

---

### 5. Key Features and Configuration Options

**Build-time Configuration (CMake):**
- `CONFIG_SYSTEM_TRAY` - System tray icon support
- `CONFIG_FLUID_SERVER` - FluidSynth server support
- `CONFIG_PIPEWIRE` - PipeWire audio support
- `CONFIG_XUNIQUE` - Single instance support
- `CONFIG_GRADIENT` - Gradient visual effects
- `CONFIG_QT6` - Qt6 build preference (default: yes)

**User Configuration File:** `$HOME/.config/rncbc.org/Qsynth.conf`

---

### 6. Build System

- **Build Tool:** CMake (minimum 3.15)
- **Language:** C++17
- **Framework:** Qt 5.15+ or Qt 6.x
- **Required Library:** FluidSynth
- **Optional:** PipeWire (libpipewire-0.3)

**Build Process:**
```bash
cmake [-DCMAKE_INSTALL_PREFIX=<prefix>] -B build
cmake --build build [--parallel <Njobs>]
cmake --install build
```

---

### 7. Translations

Available in 7 languages:
- Czech (cs)
- German (de)
- Spanish (es)
- French (fr)
- Georgian (ka)
- Russian (ru)
- Serbian (sr)

---

### 8. Platform Support

- **Linux:** JACK, ALSA, PulseAudio, PipeWire
- **macOS:** CoreAudio
- **Windows:** Wasapi, DirectSound

---

### 9. Developers and History

- Originally created by **Rui Nuno Capela**, **Richard Bown**, and **Chris Cannam**
- Inspired by QjackCtl
- Currently maintained with contributions from **Pedro Lopez-Cabanillas**
- Originally conceived for use with Rosegarden and other ALSA-based sequencers

---

### 10. File Statistics

- **Header files (.h):** ~20
- **Source files (.cpp):** ~20
- **UI files (.ui):** 8 dialogs
- **Translation files (.ts):** 7
- **Icons/Images:** ~30 PNG/SVG files
- **Total source lines:** ~50,000+ lines of code

<task_metadata>
session_id: ses_416fe50f9ffem2iLVOvIHSxAtG
</task_metadata>
```
```

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/README.md"
}
```
**Error:**
```
Error: File not found: /home/tebillus/repos/qsynth/README.md

Did you mean one of these?
/home/tebillus/repos/qsynth/README
```
```

```
Tool: glob

**Input:**
```json
{
  "pattern": "**/*.cpp"
}
```
**Output:**
```
/home/tebillus/repos/qsynth/src/qsynthSystemTray.cpp
/home/tebillus/repos/qsynth/src/qsynthTabBar.cpp
/home/tebillus/repos/qsynth/src/qsynthSetup.cpp
/home/tebillus/repos/qsynth/src/qsynthSetupForm.cpp
/home/tebillus/repos/qsynth/src/qsynthOptions.cpp
/home/tebillus/repos/qsynth/src/qsynthPresetForm.cpp
/home/tebillus/repos/qsynth/src/qsynthMeter.cpp
/home/tebillus/repos/qsynth/src/qsynthOptionsForm.cpp
/home/tebillus/repos/qsynth/src/qsynthPaletteForm.cpp
/home/tebillus/repos/qsynth/src/qsynthMessagesForm.cpp
/home/tebillus/repos/qsynth/src/qsynthDialVokiStyle.cpp
/home/tebillus/repos/qsynth/src/qsynthEngine.cpp
/home/tebillus/repos/qsynth/src/qsynthDialSkulptureStyle.cpp
/home/tebillus/repos/qsynth/src/qsynthKnob.cpp
/home/tebillus/repos/qsynth/src/qsynthMainForm.cpp
/home/tebillus/repos/qsynth/src/qsynthDialClassicStyle.cpp
/home/tebillus/repos/qsynth/src/qsynthDialPeppinoStyle.cpp
/home/tebillus/repos/qsynth/src/qsynthChannels.cpp
/home/tebillus/repos/qsynth/src/qsynth.cpp
/home/tebillus/repos/qsynth/src/qsynthChannelsForm.cpp
/home/tebillus/repos/qsynth/src/qsynthAboutForm.cpp
```
```

```
Tool: glob

**Input:**
```json
{
  "pattern": "**/*.hpp"
}
```
**Output:**
```
No files found
```
```

---

## Assistant (Plan · minimax-m2.1-free · 5.1s)

Now let me examine the key source files to identify specific functions for each main functionality:

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/src/qsynth.h"
}
```
**Output:**
```
<file>
00001| // qsynth.h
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
00022| #ifndef __qsynth_h
00023| #define __qsynth_h
00024| 
00025| #include "qsynthAbout.h"
00026| 
00027| #include <QApplication>
00028| 
00029| #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
00030| #if defined(Q_WS_X11)
00031| #define CONFIG_X11
00032| #endif
00033| #endif
00034| 
00035| 
00036| // Forward decls.
00037| class QWidget;
00038| class QTranslator;
00039| 
00040| #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
00041| #ifdef CONFIG_XUNIQUE
00042| #ifdef CONFIG_X11
00043| #include <QX11Info>
00044| typedef unsigned long Window;
00045| typedef unsigned long Atom;
00046| #endif	// CONFIG_X11
00047| #endif	// CONFIG_XUNIQUE
00048| #else
00049| #ifdef CONFIG_XUNIQUE
00050| class QSharedMemory;
00051| class QLocalServer;
00052| #endif	// CONFIG_XUNIQUE
00053| #endif
00054| 
00055| 
00056| //-------------------------------------------------------------------------
00057| // Singleton application instance stuff (Qt/X11 only atm.)
00058| //
00059| 
00060| class qsynthApplication : public QApplication
00061| {
00062| 	Q_OBJECT
00063| 
00064| public:
00065| 
00066| 	// Constructor.
00067| 	qsynthApplication(int& argc, char **argv);
00068| 
00069| 	// Destructor.
00070| 	~qsynthApplication();
00071| 
00072| 	// Main application widget accessors.
00073| 	void setMainWidget(QWidget *pWidget);
00074| 	QWidget *mainWidget() const
00075| 		{ return m_pWidget; }
00076| 
00077| 	// Check if another instance is running,
00078| 	// and raise its proper main widget...
00079| 	bool setup();
00080| 
00081| 	void loadTranslations(const QString& sLanguage);
00082| 
00083| 	// Install Prefix Location
00084| 	static QString prefixPath;
00085| 
00086| 	// Translations Location
00087| 	static QString translationsPath;
00088| 
00089| #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
00090| #ifdef CONFIG_XUNIQUE
00091| #ifdef CONFIG_X11
00092| 	void x11PropertyNotify(Window w);
00093| 	bool x11EventFilter(XEvent *pEv)
00094| #endif	// CONFIG_X11
00095| #endif	// CONFIG_XUNIQUE
00096| #else
00097| #ifdef CONFIG_XUNIQUE
00098| 
00099| protected slots:
00100| 	// Local server slots.
00101| 	void newConnectionSlot();
00102| 	void readyReadSlot();
00103| protected:
00104| 	// Local server/shmem setup/cleanup.
00105| 	bool setupServer();
00106| 	void clearServer();
00107| #endif	// CONFIG_XUNIQUE
00108| #endif
00109| 
00110| private:
00111| 
00112| 	// Translation support.
00113| 	QTranslator *m_pQtTranslator;
00114| 	QTranslator *m_pMyTranslator;
00115| 
00116| 	// Instance variables.
00117| 	QWidget *m_pWidget;
00118| 
00119| #ifdef CONFIG_XUNIQUE
00120| #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
00121| #ifdef CONFIG_X11
00122| 	Display *m_pDisplay;
00123| 	Atom     m_aUnique;
00124| 	Window   m_wOwner;
00125| #endif	// CONFIG_X11
00126| #else
00127| 	QString        m_sUnique;
00128| 	QSharedMemory *m_pMemory;
00129| 	QLocalServer  *m_pServer;
00130| #endif
00131| #endif	// CONFIG_XUNIQUE
00132| };
00133| 
00134| 
00135| #endif  // __qsynth_h
00136| 
00137| // end of qsynth.h
00138| 

(End of file - total 138 lines)
</file>
```
```

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/src/qsynth.cpp"
}
```
**Output:**
```
<file>
00001| // qsynth.cpp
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
00022| #include "qsynth.h"
00023| 
00024| #include "qsynthOptions.h"
00025| #include "qsynthMainForm.h"
00026| 
00027| #include "qsynthPaletteForm.h"
00028| 
00029| #include <QDir>
00030| 
00031| #include <QStyleFactory>
00032| 
00033| #include <QLibraryInfo>
00034| #include <QTranslator>
00035| #include <QLocale>
00036| 
00037| #include <QSessionManager>
00038| 
00039| #ifdef CONFIG_PIPEWIRE
00040| #include <pipewire/pipewire.h>
00041| #endif
00042| 
00043| 
00044| #if QT_VERSION < QT_VERSION_CHECK(4, 5, 0)
00045| namespace Qt {
00046| const WindowFlags WindowCloseButtonHint = WindowFlags(0x08000000);
00047| }
00048| #endif
00049| 
00050| #ifndef CONFIG_PREFIX
00051| #define CONFIG_PREFIX	"/usr/local"
00052| #endif
00053| 
00054| #ifndef CONFIG_BINDIR
00055| #define CONFIG_BINDIR	CONFIG_PREFIX "/bin"
00056| #endif
00057| 
00058| #ifndef CONFIG_DATADIR
00059| #define CONFIG_DATADIR	CONFIG_PREFIX "/share"
00060| #endif
00061| 
00062| #ifndef CONFIG_LIBDIR
00063| #if defined(Q_PROCESSOR_X86_64)
00064| #define CONFIG_LIBDIR  CONFIG_PREFIX "/lib64"
00065| #else
00066| #define CONFIG_LIBDIR  CONFIG_PREFIX "/lib"
00067| #endif
00068| #endif
00069| 
00070| #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
00071| #define CONFIG_PLUGINSDIR CONFIG_LIBDIR "/qt4/plugins"
00072| #elif QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
00073| #define CONFIG_PLUGINSDIR CONFIG_LIBDIR "/qt5/plugins"
00074| #else
00075| #define CONFIG_PLUGINSDIR CONFIG_LIBDIR "/qt6/plugins"
00076| #endif
00077| 
00078| 
00079| //-------------------------------------------------------------------------
00080| // Singleton application instance stuff (Qt/X11 only atm.)
00081| //
00082| 
00083| #ifdef CONFIG_XUNIQUE
00084| 
00085| #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
00086| #ifdef CONFIG_X11
00087| 
00088| #define QSYNTH_XUNIQUE "qsynthApplication"
00089| 
00090| #include <unistd.h> /* for gethostname() */
00091| 
00092| #include <X11/Xatom.h>
00093| #include <X11/Xlib.h>
00094| 
00095| #endif	// CONFIG_X11
00096| #else
00097| #include <QSharedMemory>
00098| #if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
00099| #include <QNativeIpcKey>
00100| #endif
00101| #include <QLocalServer>
00102| #include <QLocalSocket>
00103| #include <QHostInfo>
00104| #endif
00105| 
00106| #endif	// CONFIG_XUNIQUE
00107| 
00108| // Install Prefix Location
00109| QString qsynthApplication::prefixPath;
00110| 
00111| // Translations Location
00112| QString qsynthApplication::translationsPath;
00113| 
00114| // Constructor.
00115| qsynthApplication::qsynthApplication ( int& argc, char **argv )
00116| 	: QApplication(argc, argv),
00117| 		m_pQtTranslator(nullptr), m_pMyTranslator(nullptr), m_pWidget(nullptr)
00118| #ifdef CONFIG_XUNIQUE
00119| #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
00120| #ifdef CONFIG_X11
00121| 	, m_pDisplay(nullptr)
00122| 	, m_aUnique(0)
00123| 	, m_wOwner(0)
00124| #endif	// CONFIG_X11
00125| #else
00126| 	, m_pMemory(nullptr)
00127| 	, m_pServer(nullptr)
00128| #endif
00129| #endif	// CONFIG_XUNIQUE
00130| {
00131| #if QT_VERSION >= QT_VERSION_CHECK(5, 1, 0)
00132| 	QApplication::setApplicationName(QSYNTH_TITLE);
00133| 	QApplication::setApplicationDisplayName(QSYNTH_TITLE);
00134| 	//	QSYNTH_TITLE " - " + QObject::tr(QSYNTH_SUBTITLE));
00135| #if QT_VERSION >= QT_VERSION_CHECK(5, 7, 0)
00136| 	QApplication::setDesktopFileName(
00137| 		QString("org.rncbc.%1").arg(PROJECT_NAME));
00138| #endif
00139| 	QApplication::setApplicationVersion(PROJECT_VERSION);
00140| #endif
00141| 
00142| 	QDir appDir(QApplication::applicationDirPath());
00143| #ifndef Q_OS_WINDOWS
00144| 	appDir.cdUp();
00145| #endif
00146| 	qsynthApplication::prefixPath = appDir.path();
00147| }
00148| 
00149| 
00150| // Destructor.
00151| qsynthApplication::~qsynthApplication (void)
00152| {
00153| #ifdef CONFIG_XUNIQUE
00154| #if QT_VERSION >= QT_VERSION_CHECK(5, 0, 0)
00155| 	clearServer();
00156| #endif
00157| #endif	// CONFIG_XUNIQUE
00158| 	if (m_pMyTranslator) delete m_pMyTranslator;
00159| 	if (m_pQtTranslator) delete m_pQtTranslator;
00160| }
00161| 
00162| 
00163| // Load translation support.
00164| void qsynthApplication::loadTranslations(const QString& sLanguage)
00165| {
00166| 	QLocale loc;
00167| 	if (!sLanguage.isEmpty()) {
00168| 		loc = QLocale(sLanguage);
00169| 	}
00170| 
00171| 	QString sLocPath = qsynthApplication::prefixPath;
00172| #if defined(Q_OS_WINDOWS) || defined(Q_OS_MACOS)
00173| 	sLocPath.append("/translations");
00174| #else
00175| 	sLocPath.append(CONFIG_DATADIR "/qsynth/translations");
00176| #endif
00177| 	qsynthApplication::translationsPath = sLocPath;
00178| 
00179| 	if (loc.language() != QLocale::C) {
00180| 		// Try own Qt translation...
00181| 		m_pQtTranslator = new QTranslator(this);
00182| 		QString sLocName = "qt";
00183| 	#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
00184| 		sLocPath = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
00185| 	#else
00186| 		sLocPath = QLibraryInfo::location(QLibraryInfo::TranslationsPath);
00187| 	#endif
00188| // https://www.kdab.com/fixing-a-common-antipattern-when-loading-translations-in-qt/
00189| 		if (m_pQtTranslator->load(loc, sLocName, "_", sLocPath)) {
00190| 			QApplication::installTranslator(m_pQtTranslator);
00191| 		} else {
00192| 			delete m_pQtTranslator;
00193| 			m_pQtTranslator = nullptr;
00194| 		#ifdef CONFIG_DEBUG
00195| 			qWarning() << "Warning: no translation found for"
00196| 				<< loc.name()
00197| 				<< "path:" << sLocPath
00198| 				<< "name:" << sLocName;
00199| 		#endif
00200| 		}
00201| 		// Try own application translation...
00202| 		m_pMyTranslator = new QTranslator(this);
00203| 		sLocName = "qsynth";
00204| 		if (m_pMyTranslator->load(loc, sLocName, "_", sLocPath)) {
00205| 			QApplication::installTranslator(m_pMyTranslator);
00206| 		} else {
00207| 			sLocPath = qsynthApplication::translationsPath;
00208| 			if (m_pMyTranslator->load(loc, sLocName, "_", sLocPath)) {
00209| 				QApplication::installTranslator(m_pMyTranslator);
00210| 			} else {
00211| 				delete m_pMyTranslator;
00212| 				m_pMyTranslator = nullptr;
00213| 			#ifdef CONFIG_DEBUG
00214| 				qWarning() << "Warning: no translation found for"
00215| 					<< loc.name()
00216| 					<< "path:" << sLocPath
00217| 					<< "name:" << sLocName;
00218| 			#endif
00219| 			}
00220| 		}
00221| 	}
00222| }
00223| 
00224| 
00225| // Main application widget accessors.
00226| void qsynthApplication::setMainWidget ( QWidget *pWidget )
00227| {
00228| 	m_pWidget = pWidget;
00229| #ifdef CONFIG_XUNIQUE
00230| #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
00231| #ifdef CONFIG_X11
00232| 	m_wOwner = m_pWidget->winId();
00233| 	if (m_pDisplay && m_wOwner) {
00234| 		XGrabServer(m_pDisplay);
00235| 		XSetSelectionOwner(m_pDisplay, m_aUnique, m_wOwner, CurrentTime);
00236| 		XUngrabServer(m_pDisplay);
00237| 	}
00238| #endif	// CONFIG_X11
00239| #endif
00240| #endif	// CONFIG_XUNIQUE
00241| }
00242| 
00243| 
00244| // Check if another instance is running,
00245| // and raise its proper main widget...
00246| bool qsynthApplication::setup (void)
00247| {
00248| #ifdef CONFIG_XUNIQUE
00249| #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
00250| #ifdef CONFIG_X11
00251| 	m_pDisplay = QX11Info::display();
00252| 	if (m_pDisplay) {
00253| 		QString sUnique = QSYNTH_XUNIQUE;
00254| 		QString sUserName = QString::fromUtf8(::getenv("USER"));
00255| 		if (sUserName.isEmpty())
00256| 			sUserName = QString::fromUtf8(::getenv("USERNAME"));
00257| 		if (!sUserName.isEmpty()) {
00258| 			sUnique += ':';
00259| 			sUnique += sUserName;
00260| 		}
00261| 		char szHostName[255];
00262| 		if (::gethostname(szHostName, sizeof(szHostName)) == 0) {
00263| 			sUnique += '@';
00264| 			sUnique += QString::fromUtf8(szHostName);
00265| 		}
00266| 		m_aUnique = XInternAtom(m_pDisplay, sUnique.toUtf8().constData(), false);
00267| 		XGrabServer(m_pDisplay);
00268| 		m_wOwner = XGetSelectionOwner(m_pDisplay, m_aUnique);
00269| 		XUngrabServer(m_pDisplay);
00270| 		if (m_wOwner != None) {
00271| 			// First, notify any freedesktop.org WM
00272| 			// that we're about to show the main widget...
00273| 			Screen *pScreen = XDefaultScreenOfDisplay(m_pDisplay);
00274| 			int iScreen = XScreenNumberOfScreen(pScreen);
00275| 			XEvent ev;
00276| 			memset(&ev, 0, sizeof(ev));
00277| 			ev.xclient.type = ClientMessage;
00278| 			ev.xclient.display = m_pDisplay;
00279| 			ev.xclient.window = m_wOwner;
00280| 			ev.xclient.message_type = XInternAtom(m_pDisplay, "_NET_ACTIVE_WINDOW", false);
00281| 			ev.xclient.format = 32;
00282| 			ev.xclient.data.l[0] = 0; // Source indication.
00283| 			ev.xclient.data.l[1] = 0; // Timestamp.
00284| 			ev.xclient.data.l[2] = 0; // Requestor's currently active window (none)
00285| 			ev.xclient.data.l[3] = 0;
00286| 			ev.xclient.data.l[4] = 0;
00287| 			XSelectInput(m_pDisplay, m_wOwner, StructureNotifyMask);
00288| 			XSendEvent(m_pDisplay, RootWindow(m_pDisplay, iScreen), false,
00289| 				(SubstructureNotifyMask | SubstructureRedirectMask), &ev);
00290| 			XSync(m_pDisplay, false);
00291| 			XRaiseWindow(m_pDisplay, m_wOwner);
00292| 			// And then, let it get caught on destination
00293| 			// by QApplication::native/x11EventFilter...
00294| 			const QByteArray value = QSYNTH_XUNIQUE;
00295| 			XChangeProperty(
00296| 				m_pDisplay,
00297| 				m_wOwner,
00298| 				m_aUnique,
00299| 				m_aUnique, 8,
00300| 				PropModeReplace,
00301| 				(unsigned char *) value.data(),
00302| 				value.length());
00303| 			// Done.
00304| 			return true;
00305| 		}
00306| 	}
00307| #endif	// CONFIG_X11
00308| 	return false;
00309| #else
00310| 	return setupServer();
00311| #endif
00312| #else
00313| 	return false;
00314| #endif	// !CONFIG_XUNIQUE
00315| }
00316| 
00317| 
00318| #ifdef CONFIG_XUNIQUE
00319| #if QT_VERSION < QT_VERSION_CHECK(5, 0, 0)
00320| #ifdef CONFIG_X11
00321| 
00322| void qsynthApplication::x11PropertyNotify ( Window w )
00323| {
00324| 	if (m_pDisplay && m_pWidget && m_wOwner == w) {
00325| 		// Always check whether our property-flag is still around...
00326| 		Atom aType;
00327| 		int iFormat = 0;
00328| 		unsigned long iItems = 0;
00329| 		unsigned long iAfter = 0;
00330| 		unsigned char *pData = 0;
00331| 		if (XGetWindowProperty(
00332| 				m_pDisplay,
00333| 				m_wOwner,
00334| 				m_aUnique,
00335| 				0, 1024,
00336| 				false,
00337| 				m_aUnique,
00338| 				&aType,
00339| 				&iFormat,
00340| 				&iItems,
00341| 				&iAfter,
00342| 				&pData) == Success
00343| 			&& aType == m_aUnique && iItems > 0 && iAfter == 0) {
00344| 			// Avoid repeating it-self...
00345| 			XDeleteProperty(m_pDisplay, m_wOwner, m_aUnique);
00346| 			// Just make it always shows up fine...
00347| 			m_pWidget->showNormal();
00348| 			m_pWidget->raise();
00349| 			m_pWidget->activateWindow();
00350| 			// FIXME: Do our best speciality, although it should be
00351| 			// done iif configuration says so, we'll do it anyway!
00352| 			qsynthMainForm *pMainForm = qsynthMainForm::getInstance();
00353| 			if (pMainForm)
00354| 				pMainForm->startAllEngines();
00355| 		}
00356| 		// Free any left-overs...
00357| 		if (iItems > 0 && pData)
00358| 			XFree(pData);
00359| 	}
00360| }
00361| 
00362| bool qsynthApplication::x11EventFilter ( XEvent *pEv )
00363| {
00364| 	if (pEv->type == PropertyNotify
00365| 		&& pEv->xproperty.state == PropertyNewValue)
00366| 		x11PropertyNotify(pEv->xproperty.window);
00367| 	return QApplication::x11EventFilter(pEv);
00368| }
00369| 
00370| #endif	// CONFIG_X11
00371| #else
00372| 
00373| // Local server/shmem setup.
00374| bool qsynthApplication::setupServer (void)
00375| {
00376| 	clearServer();
00377| 
00378| 	m_sUnique = QCoreApplication::applicationName();
00379| 	QString sUserName = QString::fromUtf8(::getenv("USER"));
00380| 	if (sUserName.isEmpty())
00381| 		sUserName = QString::fromUtf8(::getenv("USERNAME"));
00382| 	if (!sUserName.isEmpty()) {
00383| 		m_sUnique += ':';
00384| 		m_sUnique += sUserName;
00385| 	}
00386| 	m_sUnique += '@';
00387| 	m_sUnique += QHostInfo::localHostName();
00388| #if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
00389| 	const QNativeIpcKey nativeKey
00390| 		= QSharedMemory::legacyNativeKey(m_sUnique);
00391| #if defined(Q_OS_UNIX)
00392| 	m_pMemory = new QSharedMemory(nativeKey);
00393| 	m_pMemory->attach();
00394| 	delete m_pMemory;
00395| #endif
00396| 	m_pMemory = new QSharedMemory(nativeKey);
00397| #else
00398| #if defined(Q_OS_UNIX)
00399| 	m_pMemory = new QSharedMemory(m_sUnique);
00400| 	m_pMemory->attach();
00401| 	delete m_pMemory;
00402| #endif
00403| 	m_pMemory = new QSharedMemory(m_sUnique);
00404| #endif
00405| 
00406| 	bool bServer = false;
00407| 	const qint64 pid = QCoreApplication::applicationPid();
00408| 	struct Data { qint64 pid; };
00409| 	if (m_pMemory->create(sizeof(Data))) {
00410| 		m_pMemory->lock();
00411| 		Data *pData = static_cast<Data *> (m_pMemory->data());
00412| 		if (pData) {
00413| 			pData->pid = pid;
00414| 			bServer = true;
00415| 		}
00416| 		m_pMemory->unlock();
00417| 	}
00418| 	else
00419| 	if (m_pMemory->attach()) {
00420| 		m_pMemory->lock(); // maybe not necessary?
00421| 		Data *pData = static_cast<Data *> (m_pMemory->data());
00422| 		if (pData)
00423| 			bServer = (pData->pid == pid);
00424| 		m_pMemory->unlock();
00425| 	}
00426| 
00427| 	if (bServer) {
00428| 		QLocalServer::removeServer(m_sUnique);
00429| 		m_pServer = new QLocalServer();
00430| 		m_pServer->setSocketOptions(QLocalServer::UserAccessOption);
00431| 		m_pServer->listen(m_sUnique);
00432| 		QObject::connect(m_pServer,
00433| 			 SIGNAL(newConnection()),
00434| 			 SLOT(newConnectionSlot()));
00435| 	} else {
00436| 		QLocalSocket socket;
00437| 		socket.connectToServer(m_sUnique);
00438| 		if (socket.state() == QLocalSocket::ConnectingState)
00439| 			socket.waitForConnected(200);
00440| 		if (socket.state() == QLocalSocket::ConnectedState) {
00441| 			socket.write(QCoreApplication::arguments().join(' ').toUtf8());
00442| 			socket.flush();
00443| 			socket.waitForBytesWritten(200);
00444| 		}
00445| 	}
00446| 
00447| 	return !bServer;
00448| }
00449| 
00450| 
00451| // Local server/shmem cleanup.
00452| void qsynthApplication::clearServer (void)
00453| {
00454| 	if (m_pServer) {
00455| 		m_pServer->close();
00456| 		delete m_pServer;
00457| 		m_pServer = nullptr;
00458| 	}
00459| 
00460| 	if (m_pMemory) {
00461| 		delete m_pMemory;
00462| 		m_pMemory = nullptr;
00463| 	}
00464| 
00465| 	m_sUnique.clear();
00466| }
00467| 
00468| 
00469| // Local server conection slot.
00470| void qsynthApplication::newConnectionSlot (void)
00471| {
00472| 	QLocalSocket *pSocket = m_pServer->nextPendingConnection();
00473| 	QObject::connect(pSocket,
00474| 		SIGNAL(readyRead()),
00475| 		SLOT(readyReadSlot()));
00476| }
00477| 
00478| // Local server data-ready slot.
00479| void qsynthApplication::readyReadSlot (void)
00480| {
00481| 	QLocalSocket *pSocket = qobject_cast<QLocalSocket *> (sender());
00482| 	if (pSocket) {
00483| 		const qint64 nread = pSocket->bytesAvailable();
00484| 		if (nread > 0) {
00485| 			const QByteArray data = pSocket->read(nread);
00486| 			// Just make it always shows up fine...
00487| 			if (m_pWidget) {
00488| 				m_pWidget->showNormal();
00489| 				m_pWidget->raise();
00490| 				m_pWidget->activateWindow();
00491| 			}
00492| 			// FIXME: Do our best speciality, although it should be
00493| 			// done iif configuration says so, we'll do it anyway!
00494| 			qsynthMainForm *pMainForm = qsynthMainForm::getInstance();
00495| 			if (pMainForm)
00496| 				pMainForm->startAllEngines();
00497| 			// Reset the server...
00498| 			setupServer();
00499| 		}
00500| 	}
00501| }
00502| 
00503| #endif
00504| #endif	// CONFIG_XUNIQUE
00505| 
00506| 
00507| //-------------------------------------------------------------------------
00508| // stacktrace - Signal crash handler.
00509| //
00510| 
00511| #ifdef CONFIG_STACKTRACE
00512| #if defined(Q_CC_GNU) && defined(Q_OS_LINUX)
00513| 
00514| #include <stdio.h>
00515| #include <errno.h>
00516| #include <signal.h>
00517| #include <unistd.h>
00518| #include <sys/wait.h>
00519| 
00520| void stacktrace ( int signo )
00521| {
00522| 	pid_t pid;
00523| 	int rc;
00524| 	int status = 0;
00525| 	char cmd[80];
00526| 
00527| 	// Reinstall default handler; prevent race conditions...
00528| 	::signal(signo, SIG_DFL);
00529| 
00530| 	static const char *shell  = "/bin/sh";
00531| 	static const char *format = "gdb -q --batch --pid=%d"
00532| 		" --eval-command='thread apply all bt'";
00533| 
00534| 	snprintf(cmd, sizeof(cmd), format, (int) getpid());
00535| 
00536| 	pid = fork();
00537| 
00538| 	// Fork failure!
00539| 	if (pid < 0)
00540| 		return;
00541| 
00542| 	// Fork child...
00543| 	if (pid == 0) {
00544| 		execl(shell, shell, "-c", cmd, nullptr);
00545| 		_exit(1);
00546| 		return;
00547| 	}
00548| 
00549| 	// Parent here: wait for child to terminate...
00550| 	do { rc = waitpid(pid, &status, 0); }
00551| 	while ((rc < 0) && (errno == EINTR));
00552| 
00553| 	// Dispatch any logging, if any...
00554| 	QApplication::processEvents(QEventLoop::AllEvents, 3000);
00555| 
00556| 	// Make sure everyone terminates...
00557| 	kill(pid, SIGTERM);
00558| 	_exit(1);
00559| }
00560| 
00561| #endif
00562| #endif
00563| 
00564| 
00565| //-------------------------------------------------------------------------
00566| // main - The main program trunk.
00567| //
00568| 
00569| int main ( int argc, char **argv )
00570| {
00571| #ifdef CONFIG_PIPEWIRE
00572| 	// Initialize PipeWire first
00573| 	::pw_init(&argc, &argv);
00574| 	::atexit(::pw_deinit);
00575| #endif
00576| 
00577| 	Q_INIT_RESOURCE(qsynth);
00578| #ifdef CONFIG_STACKTRACE
00579| #if defined(Q_CC_GNU) && defined(Q_OS_LINUX)
00580| 	::signal(SIGILL,  stacktrace);
00581| 	::signal(SIGFPE,  stacktrace);
00582| 	::signal(SIGSEGV, stacktrace);
00583| 	::signal(SIGABRT, stacktrace);
00584| 	::signal(SIGBUS,  stacktrace);
00585| #endif
00586| #endif
00587| #if QT_VERSION >= QT_VERSION_CHECK(5, 6, 0)
00588| #if QT_VERSION <  QT_VERSION_CHECK(6, 0, 0)
00589| 	QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
00590| #endif
00591| #endif
00592| 
00593| 	qsynthApplication app(argc, argv);
00594| 
00595| 	// Construct default settings; override with command line arguments.
00596| 	qsynthOptions options;
00597| 	app.loadTranslations(options.sLanguage);
00598| 	if (!options.parse_args(app.arguments())) {
00599| 		app.quit();
00600| 		return 1;
00601| 	}
00602| 
00603| 	// Have another instance running?
00604| 	if (app.setup()) {
00605| 		app.quit();
00606| 		return 2;
00607| 	}
00608| 
00609| 	// Special custom styles...
00610| 	if (QDir(CONFIG_PLUGINSDIR).exists())
00611| 		app.addLibraryPath(CONFIG_PLUGINSDIR);
00612| 	if (!options.sCustomStyleTheme.isEmpty())
00613| 		app.setStyle(QStyleFactory::create(options.sCustomStyleTheme));
00614| 
00615| 	// Custom color theme (eg. "KXStudio")...
00616| 	const QChar sep = QDir::separator();
00617| 	QString sPalettePath = QApplication::applicationDirPath();
00618| 	sPalettePath.remove(CONFIG_BINDIR);
00619| 	sPalettePath.append(CONFIG_DATADIR);
00620| 	sPalettePath.append(sep);
00621| 	sPalettePath.append(PROJECT_NAME);
00622| 	sPalettePath.append(sep);
00623| 	sPalettePath.append("palette");
00624| 	if (QDir(sPalettePath).exists()) {
00625| 		QStringList names;
00626| 		names.append("KXStudio");
00627| 		names.append("Wonton Soup");
00628| 		QStringListIterator name_iter(names);
00629| 		while (name_iter.hasNext()) {
00630| 			const QString& name = name_iter.next();
00631| 			const QFileInfo fi(sPalettePath, name + ".conf");
00632| 			if (fi.isReadable()) {
00633| 				qsynthPaletteForm::addNamedPaletteConf(
00634| 					&options.settings(), name, fi.absoluteFilePath());
00635| 			}
00636| 		}
00637| 	}
00638| 
00639| 	QPalette pal(app.palette());
00640| 	if (qsynthPaletteForm::namedPalette(
00641| 			&options.settings(), options.sCustomColorTheme, pal))
00642| 		app.setPalette(pal);
00643| 
00644| 	// Set default base font...
00645| 	if (options.iBaseFontSize > 0)
00646| 		app.setFont(QFont(app.font().family(), options.iBaseFontSize));
00647| 
00648| 	// What style do we create these forms?
00649| 	Qt::WindowFlags wflags = Qt::Window
00650| 		| Qt::CustomizeWindowHint
00651| 		| Qt::WindowTitleHint
00652| 		| Qt::WindowSystemMenuHint
00653| 		| Qt::WindowMinMaxButtonsHint
00654| 		| Qt::WindowCloseButtonHint;
00655| 	if (options.bKeepOnTop)
00656| 		wflags |= Qt::Tool;
00657| 	// Construct the main form, and show it to the world.
00658| 	qsynthMainForm w(nullptr, wflags);
00659| 	w.setup(&options);
00660| 	// If we have a systray icon, we'll skip this.
00661| 	if (!options.bSystemTray) {
00662| 		w.show();
00663| 	//	w.adjustSize();
00664| 	}
00665| 
00666| 	// Settle this one as application main widget...
00667| 	app.setMainWidget(&w);
00668| 
00669| 	// Settle session manager shutdown (eg. logoff)...
00670| 	QObject::connect(
00671| 		&app, SIGNAL(commitDataRequest(QSessionManager&)),
00672| 		&w, SLOT(commitData(QSessionManager&)),
00673| 		Qt::DirectConnection);
00674| 
00675| 	// Register the quit signal/slot.
00676| 	app.setQuitOnLastWindowClosed(false);
00677| 
00678| 	return app.exec();
00679| }
00680| 
00681| 
00682| // end of qsynth.cpp
00683| 
00684| 

(End of file - total 684 lines)
</file>
```
```

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/src/qsynthEngine.h"
}
```
**Output:**
```
<file>
00001| // qsynthEngine.h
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
00022| #ifndef __qsynthEngine_h
00023| #define __qsynthEngine_h
00024| 
00025| #include "qsynthOptions.h"
00026| 
00027| 
00028| //-------------------------------------------------------------------------
00029| // qsynthEngine - Meta-fluidsynth engine structure class.
00030| //
00031| 
00032| class qsynthEngine
00033| {
00034| public:
00035| 
00036| 	// Constructor.
00037| 	qsynthEngine(qsynthOptions *pOptions, const QString& sName = QString());
00038| 	// Default destructor.
00039| 	~qsynthEngine();
00040| 
00041| 	// Engine predicate.
00042| 	bool isDefault() const;
00043| 
00044| 	// Engine setup accessor.
00045| 	qsynthSetup *setup();
00046| 	
00047| 	// Engine name accessors.
00048| 	const QString& name() const;
00049| 	void setName(const QString& sName);
00050| 
00051| 	// Engine member public variables.
00052| 	fluid_synth_t        *pSynth;
00053| 	fluid_audio_driver_t *pAudioDriver;
00054| 	fluid_midi_router_t  *pMidiRouter;
00055| 	fluid_midi_driver_t  *pMidiDriver;
00056| 	fluid_player_t       *pPlayer;
00057| 	fluid_server_t       *pServer;
00058| 
00059| 	// Dirty MIDI event trackers.
00060| 	int iMidiEvent;
00061| 	int iMidiState;
00062| 
00063| 	// Current peak level meters (pseudo-stereo).
00064| 	bool  bMeterEnabled;
00065| 	float fMeterValue[2];
00066| 
00067| private:
00068| 
00069| 	// Engine member variables.
00070| 	bool           m_bDefault;
00071| 	qsynthSetup   *m_pSetup;
00072| 	QString        m_sName;
00073| };
00074| 
00075| 
00076| #endif  // __qsynthEngine_h
00077| 
00078| 
00079| // end of qsynthEngine.h
00080| 

(End of file - total 80 lines)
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

## Assistant (Plan · minimax-m2.1-free · 7.3s)

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/src/qsynthMainForm.h"
}
```
**Output:**
```
<file>
00001| // qsynthMainForm.h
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
00022| #ifndef __qsynthMainForm_h
00023| #define __qsynthMainForm_h
00024| 
00025| #include "ui_qsynthMainForm.h"
00026| 
00027| #include <QMenu>
00028| 
00029| 
00030| // Forward declarations
00031| class qsynthOptions;
00032| class qsynthMessagesForm;
00033| class qsynthChannelsForm;
00034| 
00035| #ifdef CONFIG_SYSTEM_TRAY
00036| class qsynthSystemTray;
00037| #endif
00038| 
00039| class QSocketNotifier;
00040| class QSessionManager;
00041| class QMimeSource;
00042| 
00043| 
00044| //----------------------------------------------------------------------------
00045| // qsynthMainForm -- UI wrapper form.
00046| 
00047| class qsynthMainForm : public QWidget
00048| {
00049| 	Q_OBJECT
00050| 
00051| public:
00052| 
00053| 	// Constructor.
00054| 	qsynthMainForm(QWidget *pParent = nullptr,
00055| 		Qt::WindowFlags wflags = Qt::WindowFlags());
00056| 	// Destructor.
00057| 	~qsynthMainForm();
00058| 
00059| 	static qsynthMainForm *getInstance();
00060| 
00061| 	void setup(qsynthOptions *pOptions);
00062| 
00063| 	void appendMessages(const QString& sText);
00064| 	void appendMessagesColor(const QString& sText, const QColor& rgb);
00065| 	void appendMessagesText(const QString& sText);
00066| 	void appendMessagesError(const QString& sText);
00067| 
00068| 	bool deleteEngineTab(qsynthEngine *pEngine, int iTab);
00069| 	bool setupEngineTab(qsynthEngine *pEngine, int iTab);
00070| 
00071| 	void startAllEngines();
00072| 
00073| 	bool startEngine(qsynthEngine *pEngine);
00074| 	void stopEngine(qsynthEngine *pEngine);
00075| 
00076| 	void restartAllEngines();
00077| 	void restartEngine(qsynthEngine *pEngine);
00078| 	void resetEngine(qsynthEngine *pEngine);
00079| 
00080| 	enum KnobStyle { Classic, Vokimon, Peppino, Skulpture, Legacy };
00081| 
00082| 	void stabilizeForm();
00083| 	void stabilizeFormEx();
00084| 
00085| protected slots:
00086| 
00087| 	void stdoutNotifySlot(int);
00088| 	void sigtermNotifySlot(int);
00089| 
00090| 	void programReset();
00091| 	void systemReset();
00092| 	void promptRestart();
00093| 
00094| 	void newEngine();
00095| 	void deleteEngine();
00096| 
00097| 	void toggleMainForm();
00098| 	void toggleMessagesForm();
00099| 	void toggleChannelsForm();
00100| 
00101| 	void showSetupForm();
00102| 	void showOptionsForm();
00103| 	void showAboutForm();
00104| 
00105| 	void tabSelect(int);
00106| 
00107| 	void tabContextMenu(int, const QPoint&);
00108| 
00109| 	void timerSlot();
00110| 
00111| 	void reverbActivate(bool);
00112| 	void chorusActivate(bool);
00113| 
00114| 	void gainChanged(int);
00115| 	void reverbChanged(int);
00116| 	void chorusChanged(int);
00117| 
00118| 	void activateEnginesMenu(QAction*);
00119| 
00120| 	void quitMainForm();
00121| 
00122| 	void commitData(QSessionManager& sm);
00123| 
00124| protected:
00125| 
00126| 	bool queryClose();
00127| 
00128| 	void showEvent(QShowEvent *pShowEvent);
00129| 	void hideEvent(QHideEvent *pHideEvent);
00130| 	void closeEvent(QCloseEvent *pCloseEvent);
00131| 
00132| 	void appendStdoutBuffer(const QString& s);
00133| 	void processStdoutBuffer();
00134| 	void flushStdoutBuffer();
00135| 
00136| 	bool stdoutBlock(int fd, bool bBlock) const;
00137| 
00138| 	void playLoadFiles(qsynthEngine *pEngine, const QStringList& files, bool bSetup);
00139| 
00140| 	bool decodeDragFiles(const QMimeSource *pEvent, QStringList& files);
00141| 	void dragEnterEvent(QDragEnterEvent *pDragEnterEvent);
00142| 	void dropEvent(QDropEvent *pDropEvent);
00143| 
00144| 	void updateMessagesFont();
00145| 	void updateMessagesLimit();
00146| 	void updateOutputMeters();
00147| #ifdef CONFIG_SYSTEM_TRAY
00148| 	void updateSystemTray();
00149| #endif
00150| 
00151| 	void updateContextMenu();
00152| 
00153| 	qsynthEngine *currentEngine() const;
00154| 
00155| 	void setEngineGain(qsynthEngine *pEngine, float fGain);
00156| 	void setEngineReverbOn(qsynthEngine *pEngine, bool bActive);
00157| 	void setEngineReverb(qsynthEngine *pEngine,
00158| 		double fRoom, double fDamp, double fWidth, double fLevel);
00159| 	void setEngineChorusOn(qsynthEngine *pEngine, bool bActive);
00160| 	void setEngineChorus(qsynthEngine *pEngine,
00161| 		int iNr, double fLevel, double fSpeed, double fDepth, int iType);
00162| 
00163| 	void loadPanelSettings(qsynthEngine *pEngine, bool bUpdate);
00164| 	void savePanelSettings(qsynthEngine *pEngine);
00165| 
00166| 	void resetChannelsForm(qsynthEngine *pEngine, bool fPreset);
00167| 
00168| 	void resetGain();
00169| 	void resetReverb();
00170| 	void resetChorus();
00171| 
00172| 	void updateGain();
00173| 	void updateReverb();
00174| 	void updateChorus();
00175| 
00176| 	void refreshGain();
00177| 	void refreshReverb();
00178| 	void refreshChorus();
00179| 
00180| 	void contextMenuEvent(QContextMenuEvent *pEvent);
00181| 
00182| 	void updateKnobs();
00183| 
00184| private:
00185| 
00186| 	// The Qt-designer UI struct...
00187| 	Ui::qsynthMainForm m_ui;
00188| 
00189| 	// Instance variables.
00190| 	qsynthOptions *m_pOptions;
00191| 
00192| 	int m_iTimerDelay;
00193| 	int m_iCurrentTab;
00194| 
00195| 	QSocketNotifier *m_pStdoutNotifier;
00196| 	QSocketNotifier *m_pSigtermNotifier;
00197| 
00198| 	qsynthMessagesForm *m_pMessagesForm;
00199| 	qsynthChannelsForm *m_pChannelsForm;
00200| 
00201| 	int m_iGainChanged;
00202| 	int m_iReverbChanged;
00203| 	int m_iChorusChanged;
00204| 	int m_iGainUpdated;
00205| 	int m_iReverbUpdated;
00206| 	int m_iChorusUpdated;
00207| 
00208| 	QString m_sStdoutBuffer;
00209| 
00210| #ifdef CONFIG_SYSTEM_TRAY
00211| 	qsynthSystemTray *m_pSystemTray;
00212| 	int m_iSystemTrayState;
00213| 	bool m_bQuitClose;
00214| #endif
00215| 
00216| 	bool m_bQuitForce;
00217| 
00218| 	// Common context menu.
00219| 	QMenu m_menu;
00220| 
00221| 	// Kind-of singleton reference.
00222| 	static qsynthMainForm *g_pMainForm;
00223| 
00224| 	// Style for qsynthKnob (QDial) widgets
00225| 	QStyle* m_pKnobStyle;	
00226| };
00227| 
00228| 
00229| #endif	// __qsynthMainForm_h
00230| 
00231| 
00232| // end of qsynthMainForm.h
00233| 

(End of file - total 233 lines)
</file>
```
```

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/src/qsynthMainForm.cpp"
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
00101| //-------------------------------------------------------------------------
00102| // Fix deprecated Reverb/Chorus API (FluidSynth >= 2.2.0).
00103| //
00104| #if (FLUIDSYNTH_VERSION_MAJOR >= 2 && FLUIDSYNTH_VERSION_MINOR >= 2) || (FLUIDSYNTH_VERSION_MAJOR > 2)
00105| 
00106| static void qsynth_set_reverb_on(fluid_synth_t *synth, int on)
00107| 	{ ::fluid_synth_reverb_on(synth, 0, on); }
00108| 
00109| static void qsynth_set_reverb (
00110| 	fluid_synth_t *synth, double roomsize, double damp, double width, double level )
00111| {
00112| 	::fluid_synth_set_reverb_group_roomsize(synth, 0, roomsize);
00113| 	::fluid_synth_set_reverb_group_damp(synth, 0, damp);
00114| 	::fluid_synth_set_reverb_group_width(synth, 0, width);
00115| 	::fluid_synth_set_reverb_group_level(synth, 0, level);
00116| }
00117| 
00118| static void qsynth_get_reverb (
00119| 	fluid_synth_t *synth, double *roomsize, double *damp, double *width, double *level )
00120| {
00121| 	::fluid_synth_get_reverb_group_roomsize(synth, 0, roomsize);
00122| 	::fluid_synth_get_reverb_group_damp(synth, 0, damp);
00123| 	::fluid_synth_get_reverb_group_width(synth, 0, width);
00124| 	::fluid_synth_get_reverb_group_level(synth, 0, level);
00125| }
00126| 
00127| static void qsynth_set_chorus_on(fluid_synth_t *synth, int on)
00128| 	{ ::fluid_synth_chorus_on(synth, 0, on); }
00129| 
00130| static void qsynth_set_chorus (
00131| 	fluid_synth_t *synth, int nr, double level, double speed, double depth, int type )
00132| {
00133| 	::fluid_synth_set_chorus_group_nr(synth, 0, nr);
00134| 	::fluid_synth_set_chorus_group_level(synth, 0, level);
00135| 	::fluid_synth_set_chorus_group_speed(synth, 0, speed);
00136| 	::fluid_synth_set_chorus_group_depth(synth, 0, depth);
00137| 	::fluid_synth_set_chorus_group_type(synth, 0, type);
00138| }
00139| 
00140| static void qsynth_get_chorus (
00141| 	fluid_synth_t *synth, int *nr, double *level, double *speed, double *depth, int *type )
00142| {
00143| 	::fluid_synth_get_chorus_group_nr(synth, 0, nr);
00144| 	::fluid_synth_get_chorus_group_level(synth, 0, level);
00145| 	::fluid_synth_get_chorus_group_speed(synth, 0, speed);
00146| 	::fluid_synth_get_chorus_group_depth(synth, 0, depth);
00147| 	::fluid_synth_get_chorus_group_type(synth, 0, type);
00148| }
00149| 
00150| #else
00151| 
00152| static void qsynth_set_reverb_on(fluid_synth_t *synth, int on)
00153| 	{ ::fluid_synth_set_reverb_on(synth, on); }
00154| 
00155| static void qsynth_set_reverb (
00156| 	fluid_synth_t *synth, double roomsize, double damp, double width, double level )
00157| {
00158| 	::fluid_synth_set_reverb_roomsize(synth, roomsize);
00159| 	::fluid_synth_set_reverb_damp(synth, damp);
00160| 	::fluid_synth_set_reverb_width(synth, width);
00161| 	::fluid_synth_set_reverb_level(synth, level);
00162| }
00163| 
00164| static void qsynth_get_reverb (
00165| 	fluid_synth_t *synth, double *roomsize, double *damp, double *width, double *level )
00166| {
00167| 	*roomsize = ::fluid_synth_get_reverb_roomsize(synth);
00168| 	*damp = ::fluid_synth_get_reverb_damp(synth);
00169| 	*width = ::fluid_synth_get_reverb_width(synth);
00170| 	*level = ::fluid_synth_get_reverb_level(synth);
00171| }
00172| 
00173| static void qsynth_set_chorus_on(fluid_synth_t *synth, int on)
00174| 	{ ::fluid_synth_set_chorus_on(synth, on); }
00175| 
00176| static void qsynth_set_chorus (
00177| 	fluid_synth_t *synth, int nr, double level, double speed, double depth, int type )
00178| {
00179| 	::fluid_synth_set_chorus_nr(synth, nr);
00180| 	::fluid_synth_set_chorus_level(synth, level);
00181| 	::fluid_synth_set_chorus_speed(synth, speed);
00182| 	::fluid_synth_set_chorus_depth(synth, depth);
00183| 	::fluid_synth_set_chorus_type(synth, type);
00184| }
00185| 
00186| static void qsynth_get_chorus (
00187| 	fluid_synth_t *synth, int *nr, double *level, double *speed, double *depth, int *type )
00188| {
00189| 	*nr = ::fluid_synth_get_chorus_nr(synth);
00190| 	*level = ::fluid_synth_get_chorus_level(synth);
00191| #ifdef CONFIG_FLUID_SYNTH_GET_CHORUS_SPEED
00192| 	*speed = ::fluid_synth_get_chorus_speed(synth);
00193| #else
00194| 	*speed = ::fluid_synth_get_chorus_speed_Hz(synth);
00195| #endif
00196| #ifdef CONFIG_FLUID_SYNTH_GET_CHORUS_DEPTH
00197| 	*depth = ::fluid_synth_get_chorus_depth(synth);
00198| #else
00199| 	*depth = ::fluid_synth_get_chorus_depth_ms(synth);
00200| #endif
00201| 	*type = ::fluid_synth_get_chorus_type(synth);
00202| }
00203| 
00204| #endif
00205| 
00206| 
00207| //-------------------------------------------------------------------------
00208| // UNIX Signal handling support stuff.
00209| 
00210| #ifdef HAVE_SIGNAL_H
00211| 
00212| #include <sys/types.h>
00213| #include <sys/socket.h>
00214| 
00215| #include <signal.h>
00216| 
00217| // File descriptor for SIGTERM notifier.
00218| static int g_fdSigterm[2] = { QSYNTH_FDNIL, QSYNTH_FDNIL };
00219| 
00220| // Unix SIGTERM signal handler.
00221| static void qsynth_sigterm_handler ( int /* signo */ )
00222| {
00223| 	char c = 1;
00224| 
00225| 	(void) (::write(g_fdSigterm[0], &c, sizeof(c)) > 0);
00226| }
00227| 
00228| #endif	// HAVE_SIGNAL_H
00229| 
00230| 
00231| // Needed for lroundf()
00232| #ifdef CONFIG_ROUND
00233| #include <QtMath>
00234| #else
00235| static inline long lroundf ( float x )
00236| {
00237| 	if (x >= 0.0f)
00238| 		return long(x + 0.5f);
00239| 	else
00240| 		return long(x - 0.5f);
00241| }
00242| #endif
00243| 
00244| 
00245| // The current selected engine.
00246| static qsynthEngine *g_pCurrentEngine = nullptr;
00247| 
00248| 
00249| #ifdef  CONFIG_FLUID_SERVER
00250| #ifndef CONFIG_NEW_FLUID_SERVER
00251| 
00252| // Hold last shell/server port in use.
00253| static int g_iLastShellPort = 0;
00254| 
00255| // Needed for server mode.
00256| static fluid_cmd_handler_t *qsynth_newclient ( void *data, char * )
00257| {
00258| 	qsynthEngine *pEngine = (qsynthEngine *) data;
00259| 	if (pEngine)
00260| 		return ::new_fluid_cmd_handler(pEngine->pSynth);
00261| 	else
00262| 		return nullptr;
00263| }
00264| 
00265| #endif
00266| #endif
00267| 
00268| 
00269| //-------------------------------------------------------------------------
00270| // Audio driver processing stub.
00271| 
00272| int qsynth_process ( void *pvData, int len,
00273| 	int nfx, float **fx, int nout, float **out )
00274| {
00275| 	qsynthEngine *pEngine = (qsynthEngine *) pvData;
00276| #if FLUIDSYNTH_VERSION_MAJOR >= 2
00277| 	nfx = nout; fx = out;
00278| #endif
00279| 	// Call the synthesizer process function to fill
00280| 	// the output buffers with its audio output.
00281| 	return ::fluid_synth_process(pEngine->pSynth, len, nfx, fx, nout, out);
00282| }
00283| 
00284| int qsynth_process_meters ( void *pvData, int len,
00285| 	int nfx, float **fx, int nout, float **out )
00286| {
00287| 	qsynthEngine *pEngine = (qsynthEngine *) pvData;
00288| #if FLUIDSYNTH_VERSION_MAJOR >= 2
00289| 	nfx = nout; fx = out;
00290| #endif
00291| 	// Call the synthesizer process function to fill
00292| 	// the output buffers with its audio output.
00293| 	if (::fluid_synth_process(pEngine->pSynth, len, nfx, fx, nout, out) != 0)
00294| 		return -1;
00295| 	// Now find the peak level for this buffer run...
00296| 	if (pEngine == g_pCurrentEngine) {
00297| 		for (int i = 0; i < nout; ++i) {
00298| 			const float *out_i = out[i];
00299| 			for (int j = 0; j < len; ++j) {
00300| 				const float fValue = out_i[j];
00301| 				if (pEngine->fMeterValue[i & 1] < fValue)
00302| 					pEngine->fMeterValue[i & 1] = fValue;
00303| 			}
00304| 		}
00305| 	}
00306| 	// Surely a success :)
00307| 	return 0;
00308| }
00309| 
00310| 
00311| //-------------------------------------------------------------------------
00312| // Midi router stubs to have some midi activity feedback.
00313| 
00314| #define QSYNTH_MIDI_NOTE_OFF            0x80
00315| #define QSYNTH_MIDI_NOTE_ON             0x90
00316| #define QSYNTH_MIDI_CONTROL_CHANGE      0xb0
00317| #define QSYNTH_MIDI_PROGRAM_CHANGE      0xc0
00318| 
00319| #define QSYNTH_MIDI_CC_BANK_SELECT_MSB  0x00
00320| #define QSYNTH_MIDI_CC_BANK_SELECT_LSB  0x20
00321| #define QSYNTH_MIDI_CC_ALL_SOUND_OFF    0x78
00322| 
00323| 
00324| struct qsynth_midi_channel
00325| {
00326| 	int iEvent;     // Event occurrence accumulator.
00327| 	int iState;     // Activity state tracker.
00328| 	int iChange;    // Change activity accumulator.
00329| };
00330| 
00331| 
00332| static int                  g_iMidiChannels  = 0;
00333| static qsynth_midi_channel *g_pMidiChannels  = nullptr;
00334| 
00335| 
00336| static void qsynth_midi_event ( qsynthEngine *pEngine,
00337| 	fluid_midi_event_t *pMidiEvent )
00338| {
00339| 	pEngine->iMidiEvent++;
00340| 
00341| 	if (g_pMidiChannels && pEngine == g_pCurrentEngine) {
00342| 		const int iChan = ::fluid_midi_event_get_channel(pMidiEvent);
00343| 	#ifdef CONFIG_DEBUG
00344| 		const int iType = ::fluid_midi_event_get_type(pMidiEvent);
00345| 		const int iKey  = ::fluid_midi_event_get_control(pMidiEvent);
00346| 		const int iVal  = ::fluid_midi_event_get_value(pMidiEvent);
00347| 		qDebug("Type=%03d (0x%02x) Chan=%02d Key=%03d (0x%02x) Val=%03d (0x%02x).",
00348| 			iType, iType, iChan, iKey, iKey, iVal, iVal);
00349| 	#endif
00350| 		if (iChan >= 0 && iChan < g_iMidiChannels) {
00351| 			switch (::fluid_midi_event_get_type(pMidiEvent)) {
00352| 			case QSYNTH_MIDI_CONTROL_CHANGE: {
00353| 				// Avoid bank selects or global control changes...
00354| 				const int iCC = ::fluid_midi_event_get_control(pMidiEvent);
00355| 				if (iCC == QSYNTH_MIDI_CC_BANK_SELECT_MSB ||
00356| 					iCC == QSYNTH_MIDI_CC_BANK_SELECT_LSB ||
00357| 					iCC >= QSYNTH_MIDI_CC_ALL_SOUND_OFF)
00358| 					break;
00359| 			}	// Fall thru...
00360| 			case QSYNTH_MIDI_PROGRAM_CHANGE:
00361| 				g_pMidiChannels[iChan].iChange++;
00362| 				// Fall thru...
00363| 			case QSYNTH_MIDI_NOTE_ON:
00364| 			case QSYNTH_MIDI_NOTE_OFF:
00365| 				g_pMidiChannels[iChan].iEvent++;
00366| 				break;
00367| 			}
00368| 		}
00369| 	}
00370| }
00371| 
00372| 
00373| static int qsynth_dump_postrouter ( void *pvData,
00374| 	fluid_midi_event_t *pMidiEvent )
00375| {
00376| 	qsynthEngine *pEngine = (qsynthEngine *) pvData;
00377| 	qsynth_midi_event(pEngine, pMidiEvent);
00378| 	return ::fluid_midi_dump_postrouter(pEngine->pSynth, pMidiEvent);
00379| }
00380| 
00381| 
00382| static int qsynth_handle_midi_event ( void *pvData,
00383| 	fluid_midi_event_t *pMidiEvent )
00384| {
00385| 	qsynthEngine *pEngine = (qsynthEngine *) pvData;
00386| 	qsynth_midi_event(pEngine, pMidiEvent);
00387| 	return ::fluid_synth_handle_midi_event(pEngine->pSynth, pMidiEvent);
00388| }
00389| 
00390| 
00391| //-------------------------------------------------------------------------
00392| // Scaling & Clipping helpers.
00393| 
00394| static int qsynth_set_range_value ( QDial *pDial, float fScale, float fValue )
00395| {
00396| 	int iValue = int(::lroundf(fScale * fValue));
00397| 
00398| 	if (iValue < pDial->minimum())
00399| 		iValue = pDial->minimum();
00400| 	else
00401| 	if (iValue > pDial->maximum())
00402| 		iValue = pDial->maximum();
00403| 
00404| 	pDial->setValue(iValue);
00405| 
00406| 	return iValue;
00407| }
00408| 
00409| 
00410| static float qsynth_get_range_value ( QSpinBox *pSpinBox, float fScale )
00411| {
00412| 	float fValue = float(pSpinBox->value()) / fScale;
00413| 
00414| 	const float fMinimum = float(pSpinBox->minimum()) / fScale;
00415| 	const float fMaximum = float(pSpinBox->maximum()) / fScale;
00416| 
00417| 	if (fValue < fMinimum)
00418| 		fValue = fMinimum;
00419| 	else
00420| 	if (fValue > fMaximum)
00421| 		fValue = fMaximum;
00422| 
00423| 	return fValue;
00424| }
00425| 
00426| 
00427| #ifdef QSYNTH_CUSTOM_LOADER
00428| //-------------------------------------------------------------------------
00429| // (EXPERIMENTAL) Soundfont loader: feature to avoid loading
00430| // duplicate soundfonts for multiple engines.
00431| 
00432| static
00433| struct qsynthEngineNode
00434| {
00435| 	qsynthEngine     *pEngine;
00436| 	qsynthEngineNode *pPrev;
00437| 	qsynthEngineNode *pNext;
00438| 
00439| } *g_pEngineList = nullptr;
00440| 
00441| 
00442| static int qsynth_sfont_free ( fluid_sfont_t *pSoundFont )
00443| {
00444| #ifdef CONFIG_DEBUG
00445| 	qDebug("qsynth_sfont_free(%p)", pSoundFont);
00446| #endif
00447| 	if (pSoundFont)	::free(pSoundFont);
00448| 	return 0;
00449| }
00450| 
00451| static int qsynth_sfloader_free ( fluid_sfloader_t * pLoader )
00452| {
00453| #ifdef CONFIG_DEBUG
00454| 	qDebug("qsynth_sfloader_free(%p)", pLoader);
00455| #endif
00456| 	if (pLoader) ::free(pLoader);
00457| 	return 0;
00458| }
00459| 
00460| 
00461| static fluid_sfont_t *qsynth_sfloader_load (
00462| 	fluid_sfloader_t *pLoader, const char *pszFilename )
00463| {
00464| #ifdef CONFIG_DEBUG
00465| 	qDebug("qsynth_sfloader_load(%p, \"%s\")", pLoader, pszFilename);
00466| #endif
00467| 
00468| 	if (pLoader == nullptr)
00469| 		return nullptr;
00470| 
00471| 	// Look thru all the synths' sfonts for the requested one...
00472| 	qsynthEngineNode *pNode = g_pEngineList;
00473| 	while (pNode) {
00474| 		fluid_synth_t *pSynth = (pNode->pEngine)->pSynth;
00475| 		const int iSoundFonts = ::fluid_synth_sfcount(pSynth);
00476| 		for (int i = 0; i < iSoundFonts; ++i) {
00477| 			fluid_sfont_t *pSoundFont = ::fluid_synth_get_sfont(pSynth, i);
00478| 			// Somehow get the name of this sfont...
00479| 			char *pszName = pSoundFont->get_name(pSoundFont);
00480| 			// Create a dup sfont node with our 'free' routine,
00481| 			// when we have a match
00482| 			if (::strcmp(pszName, pszFilename) == 0) {
00483| 				fluid_sfont_t *pNewSoundFont
00484| 					= (fluid_sfont_t *) ::malloc(sizeof(fluid_sfont_t));
00485| 				::memcpy(pNewSoundFont, pSoundFont, sizeof(fluid_sfont_t));
00486| 				pNewSoundFont->free = qsynth_sfont_free;
00487| 				return pNewSoundFont;
00488| 			}
00489| 		}
00490| 		pNode = pNode->pNext;
00491| 	}
00492| 
00493| 	// fluidsynth will call next (or default) loader...
00494| 	return nullptr;
00495| }
00496| 
00497| #endif	// QSYNTH_CUSTOM_LOADER
00498| 
00499| 
00500| //----------------------------------------------------------------------------
00501| // qsynthMainForm -- UI wrapper form.
00502| 
00503| // Kind of singleton reference.
00504| qsynthMainForm *qsynthMainForm::g_pMainForm = nullptr;
00505| 
00506| // Constructor.
00507| qsynthMainForm::qsynthMainForm (
00508| 	QWidget *pParent, Qt::WindowFlags wflags )
00509| 	: QWidget(pParent, wflags), m_menu(this)
00510| {
00511| 	// Setup UI struct...
00512| 	m_ui.setupUi(this);
00513| #if QT_VERSION < QT_VERSION_CHECK(6, 1, 0)
00514| 	QWidget::setWindowIcon(QIcon(":/images/qsynth.png"));
00515| #endif
00516| 	// Pseudo-singleton reference setup.
00517| 	g_pMainForm = this;
00518| 
00519| 	m_pOptions = nullptr;
00520| 
00521| 	m_iTimerDelay = 0;
00522| 
00523| 	m_iCurrentTab = -1;
00524| 
00525| 	m_pStdoutNotifier = nullptr;
00526| 
00527| 	m_iGainChanged   = 0;
00528| 	m_iReverbChanged = 0;
00529| 	m_iChorusChanged = 0;
00530| 
00531| 	m_iGainUpdated   = 0;
00532| 	m_iReverbUpdated = 0;
00533| 	m_iChorusUpdated = 0;
00534| 
00535| 	// All forms are to be created later on setup.
00536| 	m_pMessagesForm  = nullptr;
00537| 	m_pChannelsForm  = nullptr;
00538| 
00539| #ifdef CONFIG_SYSTEM_TRAY
00540| 	// The eventual system tray widget.
00541| 	m_pSystemTray = nullptr;
00542| 	m_iSystemTrayState = 0;
00543| 	m_bQuitClose = false;
00544| #endif
00545| 
00546| 	// We're not quitting so early :)
00547| 	m_bQuitForce = false;
00548| 
00549| 	// Whether we've Qt::Tool flag (from bKeepOnTop),
00550| 	// this is actually the main last application window...
00551| 	QWidget::setAttribute(Qt::WA_QuitOnClose);
00552| 
00553| #ifdef HAVE_SIGNAL_H
00554| 
00555| 	// Set to ignore any fatal "Broken pipe" signals.
00556| 	::signal(SIGPIPE, SIG_IGN);
00557| 
00558| 	// Initialize file descriptors for SIGTERM socket notifier.
00559| 	::socketpair(AF_UNIX, SOCK_STREAM, 0, g_fdSigterm);
00560| 	m_pSigtermNotifier
00561| 		= new QSocketNotifier(g_fdSigterm[1], QSocketNotifier::Read, this);
00562| 
00563| 	QObject::connect(m_pSigtermNotifier,
00564| 		SIGNAL(activated(int)),
00565| 		SLOT(sigtermNotifySlot(int)));
00566| 
00567| 	// Install SIGTERM signal handler.
00568| 	struct sigaction sigterm;
00569| 	sigterm.sa_handler = qsynth_sigterm_handler;
00570| 	sigemptyset(&sigterm.sa_mask);
00571| 	sigterm.sa_flags = 0;
00572| 	sigterm.sa_flags |= SA_RESTART;
00573| 	::sigaction(SIGTERM, &sigterm, nullptr);
00574| 	::sigaction(SIGQUIT, &sigterm, nullptr);
00575| 
00576| 	// Ignore SIGHUP/SIGINT signals.
00577| 	::signal(SIGHUP, SIG_IGN);
00578| 	::signal(SIGINT, SIG_IGN);
00579| 
00580| 	// Also ignore SIGUSR1 (LADISH Level 1).
00581| 	::signal(SIGUSR1, SIG_IGN);
00582| 
00583| #else	// HAVE_SIGNAL_H
00584| 
00585| 	m_pSigtermNotifier = nullptr;
00586| 
00587| #endif	// !HAVE_SIGNAL_H
00588| 
00589| 	m_ui.GainSpinBox->setAccelerated(true);
00590| 	m_ui.ReverbRoomSpinBox->setAccelerated(true);
00591| 	m_ui.ReverbDampSpinBox->setAccelerated(true);
00592| 	m_ui.ReverbWidthSpinBox->setAccelerated(true);
00593| 	m_ui.ReverbLevelSpinBox->setAccelerated(true);
00594| 	m_ui.ChorusNrSpinBox->setAccelerated(true);
00595| 	m_ui.ChorusLevelSpinBox->setAccelerated(true);
00596| 	m_ui.ChorusSpeedSpinBox->setAccelerated(true);
00597| 	m_ui.ChorusDepthSpinBox->setAccelerated(true);
00598| 
00599| 	// UI connections...
00600| 	QObject::connect(m_ui.SetupPushButton,
00601| 		SIGNAL(clicked()),
00602| 		SLOT(showSetupForm()));
00603| 	QObject::connect(m_ui.GainDial,
00604| 		SIGNAL(valueChanged(int)),
00605| 		m_ui.GainSpinBox,
00606| 		SLOT(setValue(int)));
00607| 	QObject::connect(m_ui.ReverbActiveCheckBox,
00608| 		SIGNAL(toggled(bool)),
00609| 		SLOT(reverbActivate(bool)));
00610| 	QObject::connect(m_ui.ReverbRoomDial,
00611| 		SIGNAL(valueChanged(int)),
00612| 		m_ui.ReverbRoomSpinBox,
00613| 		SLOT(setValue(int)));
00614| 	QObject::connect(m_ui.ReverbDampDial,
00615| 		SIGNAL(valueChanged(int)),
00616| 		m_ui.ReverbDampSpinBox,
00617| 		SLOT(setValue(int)));
00618| 	QObject::connect(m_ui.ReverbWidthDial,
00619| 		SIGNAL(valueChanged(int)),
00620| 		m_ui.ReverbWidthSpinBox,
00621| 		SLOT(setValue(int)));
00622| 	QObject::connect(m_ui.ReverbLevelDial,
00623| 		SIGNAL(valueChanged(int)),
00624| 		m_ui.ReverbLevelSpinBox,
00625| 		SLOT(setValue(int)));
00626| 	QObject::connect(m_ui.ChorusActiveCheckBox,
00627| 		SIGNAL(toggled(bool)),
00628| 		SLOT(chorusActivate(bool)));
00629| 	QObject::connect(m_ui.ChorusNrDial,
00630| 		SIGNAL(valueChanged(int)),
00631| 		m_ui.ChorusNrSpinBox,
00632| 		SLOT(setValue(int)));
00633| 	QObject::connect(m_ui.ChorusLevelDial,
00634| 		SIGNAL(valueChanged(int)),
00635| 		m_ui.ChorusLevelSpinBox,
00636| 		SLOT(setValue(int)));
00637| 	QObject::connect(m_ui.ChorusSpeedDial,
00638| 		SIGNAL(valueChanged(int)),
00639| 		m_ui.ChorusSpeedSpinBox,
00640| 		SLOT(setValue(int)));
00641| 	QObject::connect(m_ui.ChorusDepthDial,
00642| 		SIGNAL(valueChanged(int)),
00643| 		m_ui.ChorusDepthSpinBox,
00644| 		SLOT(setValue(int)));
00645| 	QObject::connect(m_ui.ChorusTypeComboBox,
00646| 		SIGNAL(activated(int)),
00647| 		SLOT(chorusChanged(int)));
00648| 	QObject::connect(m_ui.GainSpinBox,
00649| 		SIGNAL(valueChanged(int)),
00650| 		SLOT(gainChanged(int)));
00651| 	QObject::connect(m_ui.ReverbRoomSpinBox,
00652| 		SIGNAL(valueChanged(int)),
00653| 		SLOT(reverbChanged(int)));
00654| 	QObject::connect(m_ui.ReverbDampSpinBox,
00655| 		SIGNAL(valueChanged(int)),
00656| 		SLOT(reverbChanged(int)));
00657| 	QObject::connect(m_ui.ReverbWidthSpinBox,
00658| 		SIGNAL(valueChanged(int)),
00659| 		SLOT(reverbChanged(int)));
00660| 	QObject::connect(m_ui.ReverbLevelSpinBox,
00661| 		SIGNAL(valueChanged(int)),
00662| 		SLOT(reverbChanged(int)));
00663| 	QObject::connect(m_ui.ChorusNrSpinBox,
00664| 		SIGNAL(valueChanged(int)),
00665| 		SLOT(chorusChanged(int)));
00666| 	QObject::connect(m_ui.ChorusLevelSpinBox,
00667| 		SIGNAL(valueChanged(int)),
00668| 		SLOT(chorusChanged(int)));
00669| 	QObject::connect(m_ui.ChorusSpeedSpinBox,
00670| 		SIGNAL(valueChanged(int)),
00671| 		SLOT(chorusChanged(int)));
00672| 	QObject::connect(m_ui.ChorusDepthSpinBox,
00673| 		SIGNAL(valueChanged(int)),
00674| 		SLOT(chorusChanged(int)));
00675| 	QObject::connect(m_ui.ProgramResetPushButton,
00676| 		SIGNAL(clicked()),
00677| 		SLOT(programReset()));
00678| 	QObject::connect(m_ui.SystemResetPushButton,
00679| 		SIGNAL(clicked()),
00680| 		SLOT(systemReset()));
00681| 	QObject::connect(m_ui.RestartPushButton,
00682| 		SIGNAL(clicked()),
00683| 		SLOT(promptRestart()));
00684| 	QObject::connect(m_ui.ChannelsPushButton,
00685| 		SIGNAL(clicked()),
00686| 		SLOT(toggleChannelsForm()));
00687| 	QObject::connect(m_ui.QuitPushButton,
00688| 		SIGNAL(clicked()),
00689| 		SLOT(quitMainForm()));
00690| 	QObject::connect(m_ui.OptionsPushButton,
00691| 		SIGNAL(clicked()),
00692| 		SLOT(showOptionsForm()));
00693| 	QObject::connect(m_ui.MessagesPushButton,
00694| 		SIGNAL(clicked()),
00695| 		SLOT(toggleMessagesForm()));
00696| 	QObject::connect(m_ui.AboutPushButton,
00697| 		SIGNAL(clicked()),
00698| 		SLOT(showAboutForm()));
00699| 	QObject::connect(m_ui.NewEngineToolButton,
00700| 		SIGNAL(clicked()),
00701| 		SLOT(newEngine()));
00702| 	QObject::connect(m_ui.DeleteEngineToolButton,
00703| 		SIGNAL(clicked()),
00704| 		SLOT(deleteEngine()));
00705| 
00706| 	m_pKnobStyle = nullptr;
00707| }
00708| 
00709| 
00710| // Destructor.
00711| qsynthMainForm::~qsynthMainForm (void)
00712| {
00713| #ifdef HAVE_SIGNAL_H
00714| 	if (m_pSigtermNotifier)
00715| 		delete m_pSigtermNotifier;
00716| #endif
00717| 
00718| 	// Stop the press!
00719| 	const int iTabCount = m_ui.TabBar->count();
00720| 	for (int iTab = 0; iTab < iTabCount; ++iTab) {
00721| 		qsynthEngine *pEngine = m_ui.TabBar->engine(iTab);
00722| 		if (pEngine)
00723| 			stopEngine(pEngine);
00724| 	}
00725| 
00726| 	// No more options descriptor.
00727| 	m_pOptions = nullptr;
00728| 
00729| 	// Finally drop any popup widgets around...
00730| 	if (m_pMessagesForm)
00731| 		delete m_pMessagesForm;
00732| 	if (m_pChannelsForm)
00733| 		delete m_pChannelsForm;
00734| 
00735| #ifdef CONFIG_SYSTEM_TRAY
00736| 	// Quit off system tray widget.
00737| 	if (m_pSystemTray)
00738| 		delete m_pSystemTray;
00739| #endif
00740| 
00741| 	// Scrap the engines!
00742| 	for (int iTab = 0; iTab < iTabCount; ++iTab) {
00743| 		qsynthEngine *pEngine = m_ui.TabBar->engine(iTab);
00744| 		if (pEngine)
00745| 			delete pEngine;
00746| 	}
00747| 
00748| 	// Pseudo-singleton reference shut-down.
00749| 	g_pMainForm = nullptr;
00750| 
00751| 	if (m_pKnobStyle)
00752| 		delete m_pKnobStyle;
00753| }
00754| 
00755| 
00756| // Kind of singleton reference.
00757| qsynthMainForm *qsynthMainForm::getInstance (void)
00758| {
00759| 	return g_pMainForm;
00760| }
00761| 
00762| 
00763| // Make and set a proper setup step.
00764| void qsynthMainForm::setup ( qsynthOptions *pOptions )
00765| {
00766| 	// Finally, fix settings descriptor
00767| 	// and stabilize the form.
00768| 	m_pOptions = pOptions;
00769| 
00770| 	// What style do we create these forms?
00771| 	QWidget *pParent = nullptr;
00772| 	Qt::WindowFlags wflags = Qt::Window
00773| 		| Qt::CustomizeWindowHint
00774| 		| Qt::WindowTitleHint
00775| 		| Qt::WindowSystemMenuHint
00776| 		| Qt::WindowMinMaxButtonsHint
00777| 		| Qt::WindowCloseButtonHint;
00778| 	if (m_pOptions->bKeepOnTop) {
00779| 		pParent = this;
00780| 		wflags |= Qt::Tool;
00781| 	}
00782| 
00783| 	// All forms are to be created right now.
00784| 	m_pMessagesForm = new qsynthMessagesForm(pParent, wflags);
00785| 	m_pChannelsForm = new qsynthChannelsForm(pParent, wflags);
00786| 
00787| 	// Setup appropriately...
00788| 	m_pMessagesForm->setLogging(m_pOptions->bMessagesLog, m_pOptions->sMessagesLogPath);
00789| 
00790| 	// Get the default setup and dummy instace tab.
00791| 	m_ui.TabBar->addEngine(new qsynthEngine(m_pOptions));
00792| 	// And all additional custom ones...
00793| 	QStringListIterator iter(m_pOptions->engines);
00794| 	while (iter.hasNext())
00795| 		m_ui.TabBar->addEngine(new qsynthEngine(m_pOptions, iter.next()));
00796| 
00797| 	// Try to restore old window positioning.
00798| 	m_pOptions->loadWidgetGeometry(this, true);
00799| 
00800| 	// And for the whole widget gallore...
00801| 	m_pOptions->loadWidgetGeometry(m_pMessagesForm);
00802| 	m_pOptions->loadWidgetGeometry(m_pChannelsForm);
00803| 
00804| 	// Set defaults...
00805| 	updateMessagesFont();
00806| 	updateMessagesLimit();
00807| 	updateOutputMeters();
00808| #ifdef CONFIG_SYSTEM_TRAY
00809| 	updateSystemTray();
00810| #endif
00811| 	// Knobs
00812| 	updateKnobs();
00813| 
00814| #if !defined(Q_OS_WINDOWS)
00815| 	// Check if we can redirect our own stdout/stderr...
00816| 	if (m_pOptions->bStdoutCapture && ::pipe(g_fdStdout) == 0) {
00817| 		::dup2(g_fdStdout[QSYNTH_FDWRITE], STDOUT_FILENO);
00818| 		::dup2(g_fdStdout[QSYNTH_FDWRITE], STDERR_FILENO);
00819| 		stdoutBlock(g_fdStdout[QSYNTH_FDWRITE], false);
00820| 		m_pStdoutNotifier = new QSocketNotifier(
00821| 			g_fdStdout[QSYNTH_FDREAD], QSocketNotifier::Read, this);
00822| 		QObject::connect(m_pStdoutNotifier,
00823| 			SIGNAL(activated(int)),
00824| 			SLOT(stdoutNotifySlot(int)));
00825| 	}
00826| #endif
00827| 
00828| 	// We'll accept drops from now on...
00829| 	setAcceptDrops(true);
00830| 	// Initial selection...
00831| 	tabSelect(0);
00832| 	// Final startup stabilization...
00833| 	stabilizeForm();
00834| 
00835| 	// TabBar management.
00836| 	QObject::connect(m_ui.TabBar,
00837| 		SIGNAL(currentChanged(int)),
00838| 		SLOT(tabSelect(int)));
00839| 	QObject::connect(m_ui.TabBar,
00840| 		SIGNAL(contextMenuRequested(int, const QPoint &)),
00841| 		SLOT(tabContextMenu(int, const QPoint &)));
00842| 
00843| 	// Register the initial timer slot.
00844| 	QTimer::singleShot(QSYNTH_TIMER_MSECS, this, SLOT(timerSlot()));
00845| }
00846| 
00847| 
00848| // Window close event handlers.
00849| bool qsynthMainForm::queryClose (void)
00850| {
00851| 	bool bQueryClose = true;
00852| 
00853| 	// Now's the time?
00854| 	if (m_pOptions) {
00855| 	#ifdef CONFIG_SYSTEM_TRAY
00856| 		// If we're not quitting explicitly and there's an
00857| 		// active system tray icon, then just hide ourselves.
00858| 		if (!m_bQuitClose && !m_bQuitForce && isVisible()
00859| 			&& m_pOptions->bSystemTray && m_pSystemTray) {
00860| 			m_pOptions->saveWidgetGeometry(this, true);
00861| 			if (m_pOptions->bSystemTrayQueryClose) {
00862| 				const QString& sTitle
00863| 					= tr("Information");
00864| 				const QString& sText
00865| 					= tr("The program will keep running in the system tray.\n\n"
00866| 						"To terminate the program, please choose \"Quit\"\n"
00867| 						"in the context menu of the system tray icon.");
00868| 			#if 0//QSYNTH_SYSTEM_TRAY_QUERY_CLSOE
00869| 				if (QSystemTrayIcon::supportsMessages()) {
00870| 					m_pSystemTray->showMessage(
00871| 						sTitle, sText, QSystemTrayIcon::Information);
00872| 				}
00873| 				else
00874| 				QMessageBox::information(this, sTitle, sText);
00875| 			#else
00876| 				QMessageBox mbox(this);
00877| 				mbox.setIcon(QMessageBox::Information);
00878| 				mbox.setWindowTitle(sTitle);
00879| 				mbox.setText(sText);
00880| 				mbox.setStandardButtons(QMessageBox::Ok|QMessageBox::Cancel);
00881| 				QCheckBox cbox(tr("Don't show this message again"));
00882| 				cbox.setChecked(false);
00883| 				cbox.blockSignals(true);
00884| 				mbox.addButton(&cbox, QMessageBox::ActionRole);
00885| 				bQueryClose = (mbox.exec() == QMessageBox::Ok);
00886| 				if (cbox.isChecked())
00887| 					m_pOptions->bSystemTrayQueryClose = false;
00888| 			#endif
00889| 			}
00890| 			if (bQueryClose)
00891| 				hide();
00892| 			updateContextMenu();
00893| 			bQueryClose = false;
00894| 		}
00895| 	#endif
00896| 		// Dow we quit right away?
00897| 		if (bQueryClose && !m_bQuitForce && m_pOptions->bQueryClose) {
00898| 			const int iTabCount = m_ui.TabBar->count();
00899| 			for (int iTab = 0; iTab < iTabCount; ++iTab) {
00900| 				qsynthEngine *pEngine = m_ui.TabBar->engine(iTab);
00901| 				if (pEngine && pEngine->pSynth) {
00902| 					show();
00903| 					raise();
00904| 					activateWindow();
00905| 					updateContextMenu();
00906| 					const QString& sTitle
00907| 						= tr("Warning");
00908| 					const QString& sText = QSYNTH_TITLE " "
00909| 						+ tr("is about to terminate.") + "\n\n"
00910| 						+ tr("Are you sure?");
00911| 				#if 0//QSYNTH_QUERY_CLOSE
00912| 					bQueryClose = (QMessageBox::warning(this, sTitle, sText,
00913| 						QMessageBox::Ok | QMessageBox::Cancel) == QMessageBox::Ok);
00914| 				#else
00915| 					QMessageBox mbox(this);
00916| 					mbox.setIcon(QMessageBox::Warning);
00917| 					mbox.setWindowTitle(sTitle);
00918| 					mbox.setText(sText);
00919| 					mbox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
00920| 					QCheckBox cbox(tr("Don't ask this again"));
00921| 					cbox.setChecked(false);
00922| 					cbox.blockSignals(true);
00923| 					mbox.addButton(&cbox, QMessageBox::ActionRole);
00924| 					bQueryClose = (mbox.exec() == QMessageBox::Ok);
00925| 					if (bQueryClose && cbox.isChecked())
00926| 						m_pOptions->bQueryClose = false;
00927| 				#endif
00928| 					break;
00929| 				}
00930| 			}
00931| 		}
00932| 		// Some windows default fonts is here on demeand too.
00933| 		if (bQueryClose && m_pMessagesForm)
00934| 			m_pOptions->sMessagesFont = m_pMessagesForm->messagesFont().toString();
00935| 		// Try to save current positioning.
00936| 		if (bQueryClose) {
00937| 			m_pOptions->saveWidgetGeometry(m_pChannelsForm);
00938| 			m_pOptions->saveWidgetGeometry(m_pMessagesForm);
00939| 			m_pOptions->saveWidgetGeometry(this, true);
00940| 			// Close popup widgets.
00941| 			if (m_pMessagesForm)
00942| 				m_pMessagesForm->close();
00943| 			if (m_pChannelsForm)
00944| 				m_pChannelsForm->close();
00945| 		#if 0//CONFIG_SYSTEM_TRAY_0
00946| 			// And the system tray icon too.
00947| 			if (m_pSystemTray)
00948| 				m_pSystemTray->close();
00949| 		#endif
00950| 		}
00951| 	}
00952| 
00953| 	// Whether we're really quitting.
00954| #ifdef CONFIG_SYSTEM_TRAY
00955| 	m_bQuitClose = bQueryClose;
00956| #endif
00957| 	m_bQuitForce = bQueryClose;
00958| 
00959| 	return bQueryClose;
00960| }
00961| 
00962| 
00963| void qsynthMainForm::showEvent ( QShowEvent *pShowEvent )
00964| {
00965| 	QWidget::showEvent(pShowEvent);
00966| 	updateContextMenu();
00967| }
00968| 
00969| 
00970| void qsynthMainForm::hideEvent ( QHideEvent *pHideEvent )
00971| {
00972| 	QWidget::hideEvent(pHideEvent);
00973| 	updateContextMenu();
00974| }
00975| 
00976| 
00977| void qsynthMainForm::closeEvent ( QCloseEvent *pCloseEvent )
00978| {
00979| 	// Let's be sure about that...
00980| 	if (queryClose()) {
00981| 		pCloseEvent->accept();
00982| 	#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
00983| 		QApplication::exit(0);
00984| 	#else
00985| 		QApplication::quit();
00986| 	#endif
00987| 	} else {
00988| 		pCloseEvent->ignore();
00989| 	}
00990| }
00991| 
00992| 
00993| // Add dropped files to playlist or soundfont stack.
00994| void qsynthMainForm::playLoadFiles (
00995| 	qsynthEngine *pEngine, const QStringList& files, bool bSetup )
00996| {
00997| 	if (pEngine == nullptr)
00998| 		return;
00999| 	if (pEngine->pSynth == nullptr)
01000| 		return;
01001| 
01002| 	qsynthSetup *pSetup = pEngine->setup();
01003| 	if (pSetup == nullptr)
01004| 		return;
01005| 
01006| 	// Add each list item to Soundfont stack or MIDI player playlist...
01007| 	const QString sPrefix  = pEngine->name() + ": ";
01008| 	const QString sElipsis = "...";
01009| 	int   iSoundFonts = 0;
01010| 	int   iMidiFiles  = 0;
01011| 	QStringListIterator iter(files);
01012| 	while (iter.hasNext()) {
01013| 		const QString& sFilename = iter.next();
01014| 		// Is it a soundfont file...
01015| 		if (::fluid_is_soundfont(sFilename.toLocal8Bit().data())) {
01016| 			if (bSetup || !pSetup->soundfonts.contains(sFilename)) {
01017| 				appendMessagesColor(sPrefix +
01018| 					tr("Loading soundfont: \"%1\"")
01019| 					.arg(sFilename) + sElipsis, "#999933");
01020| 				if (::fluid_synth_sfload(
01021| 						pEngine->pSynth, sFilename.toLocal8Bit().data(), 1) >= 0) {
01022| 					iSoundFonts++;
01023| 					if (!bSetup) {
01024| 						pSetup->soundfonts.append(sFilename);
01025| 						pSetup->bankoffsets.append("0");
01026| 					}
01027| 				} else {
01028| 					appendMessagesError(sPrefix +
01029| 						tr("Failed to load the soundfont: \"%1\".")
01030| 						.arg(sFilename));
01031| 				}
01032| 			}
01033| 		}
01034| 		else  // Or is it a bare midifile?
01035| 		if (::fluid_is_midifile(sFilename.toLocal8Bit().data())) {
01036| 			// Destroy the MIDI player, if done already...
01037| 			if (pEngine->pPlayer &&
01038| 				::fluid_player_get_status(pEngine->pPlayer) == FLUID_PLAYER_DONE) {
01039| 				appendMessages(sPrefix + tr("Destroying MIDI player") + sElipsis);
01040| 				::delete_fluid_player(pEngine->pPlayer);
01041| 				pEngine->pPlayer = nullptr;
01042| 			}
01043| 			// Create the MIDI player, if not already...
01044| 			if (pEngine->pPlayer == nullptr) {
01045| 				appendMessages(sPrefix + tr("Creating MIDI player") + sElipsis);
01046| 				pEngine->pPlayer = ::new_fluid_player(pEngine->pSynth);
01047| 				if (pEngine->pPlayer == nullptr) {
01048| 					appendMessagesError(sPrefix +
01049| 						tr("Failed to create the MIDI player.\n\n"
01050| 						"Continuing without a player."));
01051| 				}
01052| 			}
01053| 			// Add file to the MIDI player play-list...
01054| 			if (pEngine->pPlayer) {
01055| 				appendMessagesColor(sPrefix +
01056| 					tr("Playing MIDI file: \"%1\"")
01057| 					.arg(sFilename) + sElipsis, "#99cc66");
01058| 				if (::fluid_player_add(
01059| 						pEngine->pPlayer, sFilename.toLocal8Bit().data()) >= 0) {
01060| 					iMidiFiles++;
01061| 				} else {
01062| 					appendMessagesError(sPrefix +
01063| 						tr("Failed to play MIDI file: \"%1\".")
01064| 						.arg(sFilename));
01065| 				}
01066| 			}
01067| 		}
01068| 	}
01069| 
01070| 	// Reset all presets, if applicable...
01071| 	if (!bSetup && iSoundFonts > 0) {
01072| 		resetEngine(pEngine);
01073| 		resetChannelsForm(pEngine, false);
01074| 	}
01075| 
01076| 	// Start playing, if any...
01077| 	if (pEngine->pPlayer && iMidiFiles > 0) {
01078| 		::fluid_player_set_loop(pEngine->pPlayer, 1);
01079| 		::fluid_player_play(pEngine->pPlayer);
01080| 	}
01081| }
01082| 
01083| 
01084| void qsynthMainForm::dragEnterEvent ( QDragEnterEvent* pDragEnterEvent )
01085| {
01086| 	bool bAccept = false;
01087| 
01088| 	if (pDragEnterEvent->source() == nullptr) {
01089| 		const QMimeData *pMimeData = pDragEnterEvent->mimeData();
01090| 		if (pMimeData && pMimeData->hasUrls()) {
01091| 			QListIterator<QUrl> iter(pMimeData->urls());
01092| 			while (iter.hasNext()) {
01093| 				const QString& sFilename
01094| 					= iter.next().toLocalFile();
01095| 				if (!sFilename.isEmpty()) {
01096| 					const QByteArray aFilename = sFilename.toLocal8Bit();
01097| 					const char *pszFilename = aFilename.constData();
01098| 					if (::fluid_is_midifile(pszFilename) ||
01099| 						::fluid_is_soundfont(pszFilename))
01100| 						bAccept = true;
01101| 				}
01102| 			}
01103| 		}
01104| 	}
01105| 
01106| 	if (bAccept)
01107| 		pDragEnterEvent->accept();
01108| 	else
01109| 		pDragEnterEvent->ignore();
01110| }
01111| 
01112| 
01113| void qsynthMainForm::dropEvent ( QDropEvent* pDropEvent )
01114| {
01115| 	if (pDropEvent->source())
01116| 		return;
01117| 
01118| 	const QMimeData *pMimeData = pDropEvent->mimeData();
01119| 	if (pMimeData && pMimeData->hasUrls()) {
01120| 		QStringList files;
01121| 		QListIterator<QUrl> iter(pMimeData->urls());
01122| 		while (iter.hasNext()) {
01123| 			const QString& sFilename
01124| 				= iter.next().toLocalFile();
01125| 			if (!sFilename.isEmpty())
01126| 				files.append(sFilename);
01127| 		}
01128| 		playLoadFiles(currentEngine(), files, false);
01129| 	}
01130| 
01131| }
01132| 
01133| 
01134| // SIGTERM signal handler...
01135| void qsynthMainForm::sigtermNotifySlot ( int /* fd */ )
01136| {
01137| #ifdef HAVE_SIGNAL_H
01138| 
01139| 	char c;
01140| 
01141| 	if (::read(g_fdSigterm[1], &c, sizeof(c)) > 0)
01142| 		quitMainForm();
01143| 
01144| #endif
01145| }
01146| 
01147| 
01148| #if defined(Q_CC_GNU) || defined(Q_CC_MINGW)
01149| #pragma GCC diagnostic push
01150| #pragma GCC diagnostic ignored "-Wunused-parameter"
01151| #endif
01152| 
01153| // Set stdout/stderr blocking mode.
01154| bool qsynthMainForm::stdoutBlock ( int fd, bool bBlock ) const
01155| {
01156| #if !defined(Q_OS_WINDOWS)
01157| 	const int iFlags = ::fcntl(fd, F_GETFL, 0);
01158| 	const bool bNonBlock = bool(iFlags & O_NONBLOCK);
01159| 	if (bBlock && bNonBlock)
01160| 		bBlock = (::fcntl(fd, F_SETFL, iFlags & ~O_NONBLOCK) == 0);
01161| 	else
01162| 	if (!bBlock && !bNonBlock)
01163| 		bBlock = (::fcntl(fd, F_SETFL, iFlags |  O_NONBLOCK) != 0);
01164| #endif
01165| 	return bBlock;
01166| }
01167| 
01168| 
01169| // Own stdout/stderr socket notifier slot.
01170| void qsynthMainForm::stdoutNotifySlot ( int fd )
01171| {
01172|  #if !defined(Q_OS_WINDOWS)
01173| 	// Set non-blocking reads, if not already...
01174| 	const bool bBlock = stdoutBlock(fd, false);
01175| 	// Read as much as is available...
01176| 	QString sTemp;
01177| 	char achBuffer[1024];
01178| 	const int cchBuffer = sizeof(achBuffer) - 1;
01179| 	int cchRead = ::read(fd, achBuffer, cchBuffer);
01180| 	while (cchRead > 0) {
01181| 		achBuffer[cchRead] = (char) 0;
01182| 		sTemp.append(achBuffer);
01183| 		cchRead = (bBlock ? 0 : ::read(fd, achBuffer, cchBuffer));
01184| 	}
01185| 	// Needs to be non-empty...
01186| 	if (!sTemp.isEmpty())
01187| 		appendStdoutBuffer(sTemp);
01188| #endif
01189| }
01190| 
01191| #if defined(Q_CC_GNU) || defined(Q_CC_MINGW)
01192| #pragma GCC diagnostic pop
01193| #endif
01194| 
01195| 
01196| // Stdout buffer handler -- now splitted by complete new-lines...
01197| void qsynthMainForm::appendStdoutBuffer ( const QString& s )
01198| {
01199| 	m_sStdoutBuffer.append(s);
01200| 
01201| 	processStdoutBuffer();
01202| }
01203| 
01204| void qsynthMainForm::processStdoutBuffer (void)
01205| {
01206| 	const int iLength = m_sStdoutBuffer.lastIndexOf('\n');
01207| 	if (iLength > 0) {
01208| 		QStringListIterator iter(m_sStdoutBuffer.left(iLength).split('\n'));
01209| 		while (iter.hasNext()) {
01210| 			const QString& sTemp = iter.next();
01211| 			if (!sTemp.isEmpty())
01212| 			#if defined(Q_OS_WINDOWS)
01213| 				appendMessagesText(sTemp.trimmed());
01214| 			#else
01215| 				appendMessagesText(sTemp);
01216| 			#endif
01217| 		}
01218| 		m_sStdoutBuffer.remove(0, iLength + 1);
01219| 	}
01220| }
01221| 
01222| 
01223| // Stdout flusher -- show up any unfinished line...
01224| void qsynthMainForm::flushStdoutBuffer (void)
01225| {
01226| 	processStdoutBuffer();
01227| 
01228| 	if (!m_sStdoutBuffer.isEmpty()) {
01229| 	#if defined(Q_OS_WINDOWS)
01230| 		appendMessagesText(m_sStdoutBuffer.trimmed());
01231| 	#else
01232| 		appendMessagesText(m_sStdoutBuffer);
01233| 	#endif
01234| 		m_sStdoutBuffer.clear();
01235| 	}
01236| }
01237| 
01238| 
01239| // Messages output methods.
01240| void qsynthMainForm::appendMessages ( const QString& s )
01241| {
01242| 	if (m_pMessagesForm)
01243| 		m_pMessagesForm->appendMessages(s);
01244| }
01245| 
01246| 
01247| void qsynthMainForm::appendMessagesColor ( const QString& s, const QColor& rgb )
01248| {
01249| 	if (m_pMessagesForm)
01250| 		m_pMessagesForm->appendMessagesColor(s, rgb);
01251| }
01252| 
01253| 
01254| void qsynthMainForm::appendMessagesText ( const QString& s )
01255| {
01256| 	if (m_pMessagesForm)
01257| 		m_pMessagesForm->appendMessagesText(s);
01258| }
01259| 
01260| 
01261| void qsynthMainForm::appendMessagesError ( const QString& s )
01262| {
01263| 	if (m_pMessagesForm)
01264| 		m_pMessagesForm->show();
01265| 
01266| 	appendMessagesColor(s.simplified(), Qt::red);
01267| 
01268| 	const QString& sTitle = tr("Error");
01269| #ifdef CONFIG_SYSTEM_TRAY
01270| 	if (m_pOptions->bSystemTray && m_pSystemTray
01271| 		&& QSystemTrayIcon::supportsMessages()) {
01272| 		m_pSystemTray->showMessage(sTitle, s, QSystemTrayIcon::Critical);
01273| 	}
01274| 	else
01275| #endif
01276| 	QMessageBox::critical(this, sTitle, s, QMessageBox::Cancel);
01277| }
01278| 
01279| 
01280| // Force update of the messages font.
01281| void qsynthMainForm::updateMessagesFont (void)
01282| {
01283| 	if (m_pOptions == nullptr)
01284| 		return;
01285| 
01286| 	if (m_pMessagesForm && !m_pOptions->sMessagesFont.isEmpty()) {
01287| 		QFont font;
01288| 		if (font.fromString(m_pOptions->sMessagesFont))
01289| 			m_pMessagesForm->setMessagesFont(font);
01290| 	}
01291| }
01292| 
01293| 
01294| // Update messages window line limit.
01295| void qsynthMainForm::updateMessagesLimit (void)
01296| {
01297| 	if (m_pOptions == nullptr)
01298| 		return;
01299| 
01300| 	if (m_pMessagesForm) {
01301| 		if (m_pOptions->bMessagesLimit)
01302| 			m_pMessagesForm->setMessagesLimit(m_pOptions->iMessagesLimitLines);
01303| 		else
01304| 			m_pMessagesForm->setMessagesLimit(-1);
01305| 	}
01306| }
01307| 
01308| 
01309| // Force update of the output meters visibility.
01310| void qsynthMainForm::updateOutputMeters (void)
01311| {
01312| 	if (m_pOptions == nullptr)
01313| 		return;
01314| 
01315| 	if (m_pOptions->bOutputMeters)
01316| 		m_ui.OutputGroupBox->show();
01317| 	else
01318| 		m_ui.OutputGroupBox->hide();
01319| 
01320| //	adjustSize();
01321| }
01322| 
01323| 
01324| #ifdef CONFIG_SYSTEM_TRAY
01325| 
01326| // System tray master switcher.
01327| void qsynthMainForm::updateSystemTray (void)
01328| {
01329| 	if (m_pOptions == nullptr)
01330| 		return;
01331| 
01332| 	if (!QSystemTrayIcon::isSystemTrayAvailable())
01333| 		return;
01334| 
01335| 	if (!m_pOptions->bSystemTray && m_pSystemTray) {
01336| 	//  Strange enough, this would close the application too.
01337| 	//  m_pSystemTray->close();
01338| 		delete m_pSystemTray;
01339| 		m_pSystemTray = nullptr;
01340| 	}
01341| 
01342| 	if (m_pOptions->bSystemTray && m_pSystemTray == nullptr) {
01343| 		m_pSystemTray = new qsynthSystemTray(this);
01344| 		m_pSystemTray->setContextMenu(&m_menu);
01345| 		m_pSystemTray->show();
01346| 		QObject::connect(m_pSystemTray,
01347| 			SIGNAL(clicked()),
01348| 			SLOT(toggleMainForm()));
01349| 	} else {
01350| 		// Make sure the main widget is visible.
01351| 		show();
01352| 		raise();
01353| 		activateWindow();
01354| 	}
01355| 
01356| 	updateContextMenu();
01357| }
01358| 
01359| #endif
01360| 
01361| 
01362| // Common context menu request slot.
01363| void qsynthMainForm::updateContextMenu (void)
01364| {
01365| 	if (m_pOptions == nullptr)
01366| 		return;
01367| 
01368| 	m_menu.clear();
01369| 
01370| 	QAction *pAction;
01371| 
01372| 	QString sHideMinimize = tr("Mi&nimize");
01373| 	QString sShowRestore  = tr("Rest&ore");
01374| #ifdef CONFIG_SYSTEM_TRAY
01375| 	if (m_pOptions->bSystemTray && m_pSystemTray) {
01376| 		sHideMinimize = tr("&Hide");
01377| 		sShowRestore  = tr("S&how");
01378| 	}
01379| #endif
01380| 	pAction = m_menu.addAction(isVisible() && !isMinimized()
01381| 		? sHideMinimize : sShowRestore, this, SLOT(toggleMainForm()));
01382| 	m_menu.addSeparator();
01383| 
01384| 	pAction = m_menu.addAction(QIcon(":/images/add1.png"),
01385| 		tr("&New engine..."), this, SLOT(newEngine()));
01386| 	pAction = m_menu.addAction(QIcon(":/images/remove1.png"),
01387| 		tr("&Delete"), this, SLOT(deleteEngine()));
01388| 	pAction->setEnabled(g_pCurrentEngine && !g_pCurrentEngine->isDefault());
01389| 	m_menu.addSeparator();
01390| 
01391| 	const bool bEnabled = (g_pCurrentEngine && g_pCurrentEngine->pSynth);
01392| 	pAction = m_menu.addAction(QIcon(":/images/restart1.png"),
01393| 		bEnabled ? tr("Re&start") : tr("&Start"), this, SLOT(promptRestart()));
01394| 	pAction = m_menu.addAction(QIcon(":/images/reset1.png"),
01395| 		tr("&Reset"), this, SLOT(programReset()));
01396| 	pAction->setEnabled(bEnabled);
01397| 	pAction = m_menu.addAction(QIcon(":/images/panic1.png"),
01398| 		tr("&Panic"), this, SLOT(systemReset()));
01399| 	pAction->setEnabled(bEnabled);
01400| 	m_menu.addSeparator();
01401| 	pAction = m_menu.addAction(QIcon(":/images/channels1.png"),
01402| 		tr("&Channels"), this, SLOT(toggleChannelsForm()));
01403| 	pAction->setCheckable(true);
01404| 	pAction->setChecked(m_pChannelsForm && m_pChannelsForm->isVisible());
01405| 	pAction->setEnabled(bEnabled);
01406| 	pAction = m_menu.addAction(QIcon(":/images/setup1.png"),
01407| 		tr("Set&up..."), this, SLOT(showSetupForm()));
01408| 	m_menu.addSeparator();
01409| 
01410| 	// Construct the actual engines menu,
01411| 	// overriding the last one, if any...
01412| 	// Add presets menu to the main context menu...
01413| 	QMenu *pEnginesMenu = m_menu.addMenu(tr("Engines"));
01414| 	const int iTabCount = m_ui.TabBar->count();
01415| 	for (int iTab = 0; iTab < iTabCount; ++iTab) {
01416| 		qsynthEngine *pEngine = m_ui.TabBar->engine(iTab);
01417| 		if (pEngine) {
01418| 			pAction = pEnginesMenu->addAction(pEngine->name());
01419| 			pAction->setCheckable(true);
01420| 			pAction->setChecked(pEngine == g_pCurrentEngine);
01421| 			pAction->setData(iTab);
01422| 		}
01423| 	}
01424| 	QObject::connect(pEnginesMenu,
01425| 		SIGNAL(triggered(QAction*)),
01426| 		SLOT(activateEnginesMenu(QAction*)));
01427| 	m_menu.addSeparator();
01428| 
01429| 	pAction = m_menu.addAction(QIcon(":/images/messages1.png"),
01430| 		tr("&Messages"), this, SLOT(toggleMessagesForm()));
01431| 	pAction->setCheckable(true);
01432| 	pAction->setChecked(m_pMessagesForm && m_pMessagesForm->isVisible());
01433| 	pAction = m_menu.addAction(QIcon(":/images/options1.png"),
01434| 		tr("&Options..."), this, SLOT(showOptionsForm()));
01435| //	pAction = menu.AddAction(QIcon(":/images/about1.png"),
01436| //		tr("A&bout..."), this, SLOT(showAboutForm()));
01437| 	m_menu.addSeparator();
01438| 
01439| 	pAction = m_menu.addAction(QIcon(":/images/quit1.png"),
01440| 		tr("&Quit"), this, SLOT(quitMainForm()));
01441| }
01442| 
01443| 
01444| // Stabilize current form toggle buttons that may be astray.
01445| void qsynthMainForm::stabilizeForm (void)
01446| {
01447| 	qsynthEngine *pEngine = currentEngine();
01448| 
01449| 	const bool bEnabled = (pEngine && pEngine->pSynth);
01450| 
01451| 	m_ui.GainGroupBox->setEnabled(bEnabled);
01452| 	m_ui.ReverbGroupBox->setEnabled(bEnabled);
01453| 	m_ui.ChorusGroupBox->setEnabled(bEnabled);
01454| 	m_ui.OutputGroupBox->setEnabled(bEnabled && pEngine->bMeterEnabled);
01455| 	m_ui.ProgramResetPushButton->setEnabled(bEnabled);
01456| 	m_ui.SystemResetPushButton->setEnabled(bEnabled);
01457| 	m_ui.ChannelsPushButton->setEnabled(bEnabled);
01458| 
01459| 	if (bEnabled) {
01460| 		const bool bReverbActive = m_ui.ReverbActiveCheckBox->isChecked();
01461| 		m_ui.ReverbRoomTextLabel->setEnabled(bReverbActive);
01462| 		m_ui.ReverbDampTextLabel->setEnabled(bReverbActive);
01463| 		m_ui.ReverbWidthTextLabel->setEnabled(bReverbActive);
01464| 		m_ui.ReverbLevelTextLabel->setEnabled(bReverbActive);
01465| 		m_ui.ReverbRoomDial->setEnabled(bReverbActive);
01466| 		m_ui.ReverbDampDial->setEnabled(bReverbActive);
01467| 		m_ui.ReverbWidthDial->setEnabled(bReverbActive);
01468| 		m_ui.ReverbLevelDial->setEnabled(bReverbActive);
01469| 		m_ui.ReverbRoomSpinBox->setEnabled(bReverbActive);
01470| 		m_ui.ReverbDampSpinBox->setEnabled(bReverbActive);
01471| 		m_ui.ReverbWidthSpinBox->setEnabled(bReverbActive);
01472| 		m_ui.ReverbLevelSpinBox->setEnabled(bReverbActive);
01473| 		const bool bChorusActive = m_ui.ChorusActiveCheckBox->isChecked();
01474| 		m_ui.ChorusNrTextLabel->setEnabled(bChorusActive);
01475| 		m_ui.ChorusLevelTextLabel->setEnabled(bChorusActive);
01476| 		m_ui.ChorusSpeedTextLabel->setEnabled(bChorusActive);
01477| 		m_ui.ChorusDepthTextLabel->setEnabled(bChorusActive);
01478| 		m_ui.ChorusTypeTextLabel->setEnabled(bChorusActive);
01479| 		m_ui.ChorusNrDial->setEnabled(bChorusActive);
01480| 		m_ui.ChorusLevelDial->setEnabled(bChorusActive);
01481| 		m_ui.ChorusSpeedDial->setEnabled(bChorusActive);
01482| 		m_ui.ChorusDepthDial->setEnabled(bChorusActive);
01483| 		m_ui.ChorusNrSpinBox->setEnabled(bChorusActive);
01484| 		m_ui.ChorusLevelSpinBox->setEnabled(bChorusActive);
01485| 		m_ui.ChorusSpeedSpinBox->setEnabled(bChorusActive);
01486| 		m_ui.ChorusDepthSpinBox->setEnabled(bChorusActive);
01487| 		m_ui.ChorusTypeComboBox->setEnabled(bChorusActive);
01488| 		m_ui.RestartPushButton->setText(tr("Re&start"));
01489| 	} else {
01490| 		m_ui.RestartPushButton->setText(tr("&Start"));
01491| 	}
01492| 	m_ui.RestartPushButton->setEnabled(true);
01493| 
01494| 	m_ui.DeleteEngineToolButton->setEnabled(pEngine && !pEngine->isDefault());
01495| 
01496| 	m_ui.MessagesPushButton->setChecked(
01497| 		m_pMessagesForm && m_pMessagesForm->isVisible());
01498| 	m_ui.ChannelsPushButton->setChecked(
01499| 		m_pChannelsForm && m_pChannelsForm->isVisible());
01500| }
01501| 
01502| 
01503| void qsynthMainForm::stabilizeFormEx (void)
01504| {
01505| 	updateContextMenu();
01506| 
01507| 	stabilizeForm();
01508| }
01509| 
01510| 
01511| // Program reset command slot (all channels).
01512| void qsynthMainForm::programReset (void)
01513| {
01514| 	m_ui.ProgramResetPushButton->setEnabled(false);
01515| 
01516| 	resetGain();
01517| 	resetReverb();
01518| 	resetChorus();
01519| 
01520| 	resetEngine(currentEngine());
01521| 	if (m_pChannelsForm)
01522| 		m_pChannelsForm->resetAllChannels(true);
01523| 	stabilizeForm();
01524| }
01525| 
01526| 
01527| // System reset command slot.
01528| void qsynthMainForm::systemReset (void)
01529| {
01530| 	m_ui.SystemResetPushButton->setEnabled(false);
01531| 
01532| 	qsynthEngine *pEngine = currentEngine();
01533| 	if (pEngine && pEngine->pSynth) {
01534| 	#ifdef CONFIG_FLUID_SYSTEM_RESET
01535| 		appendMessagesColor(pEngine->name()
01536| 			+ ": fluid_synth_system_reset()", "#993366");
01537| 		::fluid_synth_system_reset(pEngine->pSynth);
01538| 	#else
01539| 		appendMessagesColor(pEngine->name()
01540| 			+ ": fluid_synth_program_reset()", "#996666");
01541| 		::fluid_synth_program_reset(pEngine->pSynth);
01542| 	#endif
01543| 		if (m_pChannelsForm)
01544| 			m_pChannelsForm->resetAllChannels(true);
01545| 	}
01546| 	stabilizeForm();
01547| }
01548| 
01549| 
01550| // Complete engine restart.
01551| void qsynthMainForm::promptRestart (void)
01552| {
01553| 	restartEngine(currentEngine());
01554| }
01555| 
01556| 
01557| // Prompt and create a new engine instance.
01558| void qsynthMainForm::newEngine (void)
01559| {
01560| 	qsynthEngine *pEngine;
01561| 	QString sName;
01562| 
01563| 	// Simple hack for finding a unused engine name...
01564| 	const QString sPrefix = QSYNTH_TITLE;
01565| 	const int iTabCount = m_ui.TabBar->count();
01566| 	int   iSuffix = iTabCount + 1; // One is always there, so try after...
01567| 	bool  bRetry  = true;
01568| 	while (bRetry) {
01569| 		sName  = sPrefix + QString::number(iSuffix++);
01570| 		bRetry = false;
01571| 		for (int iTab = 0; iTab < iTabCount && !bRetry; ++iTab) {
01572| 			pEngine = m_ui.TabBar->engine(iTab);
01573| 			if (pEngine && pEngine->name() == sName)
01574| 				bRetry = true;
01575| 		}
01576| 	}
01577| 
01578| 	// Probably a good idea to prompt for the setup dialog.
01579| 	pEngine = new qsynthEngine(m_pOptions, sName);
01580| 	if (setupEngineTab(pEngine, -1)) {
01581| 		// Success, add a new tab...
01582| 		const int iTab = m_ui.TabBar->addEngine(pEngine);
01583| 		// And try to be persistent...
01584| 		m_pOptions->newEngine(pEngine);
01585| 		// Update bar...
01586| 		m_ui.TabBar->setCurrentIndex(iTab);
01587| 		m_ui.TabBar->update();
01588| 	} else {
01589| 		// As this will not be mangaed by a qsynthTab instance,
01590| 		// we better free it up right now...
01591| 		delete pEngine;
01592| 	}
01593| 
01594| 	// Refresh context-menu...
01595| 	updateContextMenu();
01596| }
01597| 
01598| 
01599| // Delete the current engine instance.
01600| void qsynthMainForm::deleteEngine (void)
01601| {
01602| 	// Check if we're doing everything all right.
01603| 	qsynthEngine *pEngine = m_ui.TabBar->engine(m_iCurrentTab);
01604| 	if (pEngine)
01605| 		deleteEngineTab(pEngine, m_iCurrentTab);
01606| }
01607| 
01608| 
01609| // Delete and engine instance.
01610| bool qsynthMainForm::deleteEngineTab ( qsynthEngine *pEngine, int iTab )
01611| {
01612| 	if (pEngine == nullptr || iTab < 0)
01613| 		return false;
01614| 
01615| 	// Try to prompt user if he/she really wants this...
01616| 	const bool bResult = (QMessageBox::warning(this,
01617| 		tr("Warning"),
01618| 		tr("Delete fluidsynth engine:") + "\n\n" +
01619| 		pEngine->name() + "\n\n" +
01620| 		tr("Are you sure?"),
01621| 		QMessageBox::Ok | QMessageBox::Cancel)
01622| 		== QMessageBox::Ok);
01623| 
01624| 	if (bResult) {
01625| 		// First we try to stop the angine.
01626| 		stopEngine(pEngine);
01627| 		// Better nullify the current reference, if applicable.
01628| 		if (g_pCurrentEngine == pEngine)
01629| 			g_pCurrentEngine = nullptr;
01630| 		if (m_iCurrentTab == iTab)
01631| 			m_iCurrentTab = -1;
01632| 		// Nows time to remove those crappy entries...
01633| 		m_pOptions->deleteEngine(pEngine);
01634| 		// Then, we delete the instance (note that the engine object
01635| 		// is owned by the tab instance, so it will be delete here).
01636| 		m_ui.TabBar->removeEngine(iTab);
01637| 		m_ui.TabBar->update();
01638| 		tabSelect(m_ui.TabBar->currentIndex());
01639| 	}
01640| 
01641| 	return bResult;
01642| }
01643| 
01644| 
01645| // Edit settings of a given engine instance.
01646| bool qsynthMainForm::setupEngineTab ( qsynthEngine *pEngine, int iTab )
01647| {
01648| 	if (pEngine == nullptr || pEngine->setup() == nullptr)
01649| 		return false;
01650| 
01651| 	qsynthSetupForm setupForm(this);
01652| 	// Load the current instance settings.
01653| 	setupForm.setup(m_pOptions, pEngine, iTab < 0);
01654| 	// Show the instance setup dialog, then ask for a engine restart?
01655| 	if (!setupForm.exec())
01656| 		return false;
01657| 
01658| 	// Have we changed names? Ugly uh?
01659| 	m_pOptions->renameEngine(pEngine);
01660| 	if (iTab >= 0) {
01661| 		// Update main caption, if we're on current engine tab...
01662| 		if (iTab == m_ui.TabBar->currentIndex()) {
01663| 			setWindowTitle(pEngine->name());
01664| 		}
01665| 		// Finally update tab text...
01666| 		m_ui.TabBar->setTabText(iTab, pEngine->name());
01667| 	}
01668| 
01669| 	// Now we may restart this.
01670| 	restartEngine(pEngine);
01671| 
01672| 	// Done.
01673| 	return true;
01674| }
01675| 
01676| 
01677| // Main form visibility requester slot.
01678| void qsynthMainForm::toggleMainForm (void)
01679| {
01680| 	if (m_pOptions == nullptr)
01681| 		return;
01682| 
01683| 	m_pOptions->saveWidgetGeometry(this, true);
01684| 
01685| 	if (isVisible() && !isMinimized()) {
01686| 	#ifdef CONFIG_SYSTEM_TRAY
01687| 		// Hide away from sight, totally...
01688| 		if (m_pOptions->bSystemTray && m_pSystemTray)
01689| 			hide();
01690| 		else
01691| 	#endif
01692| 		// Minimize (iconify) normally.
01693| 		showMinimized();
01694| 	} else {
01695| 		// Show normally.
01696| 		showNormal();
01697| 		raise();
01698| 		activateWindow();
01699| 	}
01700| 
01701| //	updateContextMenu();
01702| }
01703| 
01704| 
01705| // Message log form requester slot.
01706| void qsynthMainForm::toggleMessagesForm (void)
01707| {
01708| 	if (m_pOptions == nullptr)
01709| 		return;
01710| 
01711| 	if (m_pMessagesForm) {
01712| 		m_pOptions->saveWidgetGeometry(m_pMessagesForm);
01713| 		if (m_pMessagesForm->isVisible()) {
01714| 			m_pMessagesForm->hide();
01715| 		} else {
01716| 			m_pMessagesForm->show();
01717| 			m_pMessagesForm->raise();
01718| 			m_pMessagesForm->activateWindow();
01719| 		}
01720| 	}
01721| 
01722| 	updateContextMenu();
01723| }
01724| 
01725| 
01726| // Channels view form requester slot.
01727| void qsynthMainForm::toggleChannelsForm (void)
01728| {
01729| 	if (m_pOptions == nullptr)
01730| 		return;
01731| 
01732| 	if (m_pChannelsForm) {
01733| 		m_pOptions->saveWidgetGeometry(m_pChannelsForm);
01734| 		if (m_pChannelsForm->isVisible()) {
01735| 			m_pChannelsForm->hide();
01736| 		} else {
01737| 			m_pChannelsForm->show();
01738| 			m_pChannelsForm->raise();
01739| 			m_pChannelsForm->activateWindow();
01740| 		}
01741| 	}
01742| 
01743| 	updateContextMenu();
01744| }
01745| 
01746| 
01747| // Instance dialog requester slot.
01748| void qsynthMainForm::showSetupForm (void)
01749| {
01750| 	const int iTab = m_ui.TabBar->currentIndex();
01751| 	if (iTab >= 0)
01752| 		setupEngineTab(m_ui.TabBar->engine(iTab), iTab);
01753| }
01754| 
01755| 
01756| // Setup dialog requester slot.
01757| void qsynthMainForm::showOptionsForm (void)
01758| {
01759| 	if (m_pOptions == nullptr)
01760| 		return;
01761| 
01762| 	qsynthOptionsForm *pOptionsForm = new qsynthOptionsForm(this);
01763| 	if (pOptionsForm) {
01764| 		// Check out some initial nullities(tm)...
01765| 		if (m_pOptions->sMessagesFont.isEmpty() && m_pMessagesForm)
01766| 			m_pOptions->sMessagesFont = m_pMessagesForm->messagesFont().toString();
01767| 		// To track down deferred or immediate changes.
01768| 		const bool    bOldMessagesLog = m_pOptions->bMessagesLog;
01769| 		const QString sOldMessagesLogPath = m_pOptions->sMessagesLogPath;
01770| 		const QString sOldMessagesFont = m_pOptions->sMessagesFont;
01771| 	#ifdef CONFIG_SYSTEM_TRAY
01772| 		const bool    bOldSystemTray = m_pOptions->bSystemTray;
01773| 	#endif
01774| 		const bool    bOldOutputMeters = m_pOptions->bOutputMeters;
01775| 		const int     bOldMessagesLimit = m_pOptions->bMessagesLimit;
01776| 		const int     iOldMessagesLimitLines = m_pOptions->iMessagesLimitLines;
01777| 		const int     iOldKnobStyle  = m_pOptions->iKnobStyle;
01778| 		const int     iOldKnobMotion = m_pOptions->iKnobMotion;
01779| 		// Load the current setup settings.
01780| 		pOptionsForm->setup(m_pOptions);
01781| 		// Show the setup dialog...
01782| 		if (pOptionsForm->exec()) {
01783| 			// Check wheather something immediate has changed.
01784| 			if (( bOldMessagesLog && !m_pOptions->bMessagesLog) ||
01785| 				(!bOldMessagesLog &&  m_pOptions->bMessagesLog) ||
01786| 				(sOldMessagesLogPath != m_pOptions->sMessagesLogPath))
01787| 				m_pMessagesForm->setLogging(
01788| 					m_pOptions->bMessagesLog, m_pOptions->sMessagesLogPath);
01789| 			if (sOldMessagesFont != m_pOptions->sMessagesFont)
01790| 				updateMessagesFont();
01791| 			if (( bOldMessagesLimit && !m_pOptions->bMessagesLimit) ||
01792| 				(!bOldMessagesLimit &&  m_pOptions->bMessagesLimit) ||
01793| 				(iOldMessagesLimitLines !=  m_pOptions->iMessagesLimitLines))
01794| 				updateMessagesLimit();
01795| 		#ifdef CONFIG_SYSTEM_TRAY
01796| 			if (( bOldSystemTray && !m_pOptions->bSystemTray) ||
01797| 				(!bOldSystemTray &&  m_pOptions->bSystemTray))
01798| 				updateSystemTray();
01799| 		#endif
01800| 			if ((iOldKnobStyle  != m_pOptions->iKnobStyle) ||
01801| 				(iOldKnobMotion != m_pOptions->iKnobMotion))
01802| 				updateKnobs();
01803| 			// There's some option(s) that need a global restart...
01804| 			if (( bOldOutputMeters  && !m_pOptions->bOutputMeters) ||
01805| 				(!bOldOutputMeters  &&  m_pOptions->bOutputMeters)) {
01806| 				updateOutputMeters();
01807| 				restartAllEngines();
01808| 			}
01809| 		}
01810| 		// Done.
01811| 		delete pOptionsForm;
01812| 	}
01813| }
01814| 
01815| 
01816| // About dialog requester slot.
01817| void qsynthMainForm::showAboutForm (void)
01818| {
01819| 	qsynthAboutForm *pAboutForm = new qsynthAboutForm(this);
01820| 	if (pAboutForm) {
01821| 		pAboutForm->exec();
01822| 		delete pAboutForm;
01823| 	}
01824| }
01825| 
01826| 
01827| // Tab selection slot.
01828| void qsynthMainForm::tabSelect ( int iTab )
01829| {
01830| 	if (iTab == m_iCurrentTab)
01831| 		return;
01832| 
01833| 	// Try to save old tab settings...
01834| 	if (m_iCurrentTab >= 0) {
01835| 		qsynthEngine *pEngine = m_ui.TabBar->engine(m_iCurrentTab);
01836| 		if (pEngine)
01837| 			savePanelSettings(pEngine);
01838| 	}
01839| 
01840| 	// Make it official.
01841| 	m_iCurrentTab = iTab;
01842| 
01843| 	// And set new ones, while refreshing views...
01844| 	if (m_iCurrentTab >= 0) {
01845| 		qsynthEngine *pEngine = m_ui.TabBar->engine(m_iCurrentTab);
01846| 		if (pEngine) {
01847| 			// Set current engine reference hack.
01848| 			g_pCurrentEngine = pEngine;
01849| 			// And do the change.
01850| 			setWindowTitle(pEngine->name());
01851| 			loadPanelSettings(pEngine, false);
01852| 			resetChannelsForm(pEngine, false);
01853| 		}
01854| 	}
01855| 

(Output truncated at 51200 bytes. Use 'offset' parameter to read beyond line 1855)
</file>
```
```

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

---

## Assistant (Plan · minimax-m2.1-free · 8.8s)

```
Tool: read

**Input:**
```json
{
  "filePath": "/home/tebillus/repos/qsynth/src/qsynthMainForm.cpp",
  "limit": 400,
  "offset": 1855
}
```
**Output:**
```
<file>
01856| 	// Update context-menu for sure...
01857| 	updateContextMenu();
01858| 
01859| 	// Finally, stabilize main form.
01860| 	stabilizeForm();
01861| }
01862| 
01863| 
01864| // Common context request slot.
01865| void qsynthMainForm::tabContextMenu ( int iTab, const QPoint& pos )
01866| {
01867| 	qsynthEngine *pEngine = m_ui.TabBar->engine(iTab);
01868| 	m_ui.TabBar->setCurrentIndex(iTab);
01869| 
01870| 	QMenu menu(this);
01871| 	QAction *pAction;
01872| 
01873| 	pAction = menu.addAction(QIcon(":/images/add1.png"),
01874| 		tr("&New engine..."), this, SLOT(newEngine()));
01875| 	pAction = menu.addAction(QIcon(":/images/remove1.png"),
01876| 		tr("&Delete"), this, SLOT(deleteEngine()));
01877| 	pAction->setEnabled(pEngine && !pEngine->isDefault());
01878| 	menu.addSeparator();
01879| 	pAction = menu.addAction(QIcon(":/images/setup1.png"),
01880| 		tr("Set&up..."), this, SLOT(showSetupForm()));
01881| 	pAction->setEnabled(pEngine != nullptr);
01882| 
01883| 	menu.exec(pos);
01884| }
01885| 
01886| 
01887| // Timer callback funtion.
01888| void qsynthMainForm::timerSlot (void)
01889| {
01890| 	// Is it the first shot on synth start after a one slot delay?
01891| 	if (m_iTimerDelay < QSYNTH_DELAY_MSECS) {
01892| 		m_iTimerDelay += QSYNTH_TIMER_MSECS;
01893| 		if (m_iTimerDelay >= QSYNTH_DELAY_MSECS) {
01894| 			// Start the press!
01895| 			const int iTabCount = m_ui.TabBar->count();
01896| 			for (int iTab = 0; iTab < iTabCount; ++iTab)
01897| 				startEngine(m_ui.TabBar->engine(iTab));
01898| 		}
01899| 	}
01900| 
01901| 	// Some global MIDI activity?
01902| 	int iTabUpdate = 0;
01903| 	const int iTabCount = m_ui.TabBar->count();
01904| 	for (int iTab = 0; iTab < iTabCount; ++iTab) {
01905| 		qsynthEngine *pEngine = m_ui.TabBar->engine(iTab);
01906| 		if (pEngine->iMidiEvent > 0) {
01907| 			pEngine->iMidiEvent = 0;
01908| 			if (pEngine->iMidiState == 0) {
01909| 				pEngine->iMidiState++;
01910| 				m_ui.TabBar->setOn(iTab, true);
01911| 				iTabUpdate++;
01912| 			#ifdef CONFIG_SYSTEM_TRAY
01913| 				// Change the system tray icon background color!
01914| 				if (m_pSystemTray && m_iSystemTrayState == 0) {
01915| 					m_iSystemTrayState++;
01916| 					m_pSystemTray->setBackground(Qt::green);
01917| 				}
01918| 			#endif
01919| 			}
01920| 		}
01921| 		else if (pEngine->iMidiEvent == 0 && pEngine->iMidiState > 0) {
01922| 			if (--(pEngine->iMidiState) == 0) {
01923| 				m_ui.TabBar->setOn(iTab, false);
01924| 				iTabUpdate++;
01925| 			}
01926| 		#ifdef CONFIG_SYSTEM_TRAY
01927| 			// Reset the system tray icon background!
01928| 			if (m_pSystemTray && m_iSystemTrayState > 0) {
01929| 				if (--m_iSystemTrayState == 0)
01930| 					m_pSystemTray->setBackground(Qt::transparent);
01931| 			}
01932| 		#endif
01933| 		}
01934| 	}
01935| 	// Have we an update?
01936| 	if (iTabUpdate > 0)
01937| 		m_ui.TabBar->update();
01938| 
01939| 	// MIDI Channel activity breakout...
01940| 	if (m_pChannelsForm) {
01941| 		for (int iChan = 0; iChan < g_iMidiChannels; ++iChan) {
01942| 			if (g_pMidiChannels[iChan].iEvent > 0) {
01943| 				g_pMidiChannels[iChan].iEvent = 0;
01944| 				// Activity tracking...
01945| 				if (g_pMidiChannels[iChan].iState == 0) {
01946| 					m_pChannelsForm->setChannelOn(iChan, true);
01947| 					g_pMidiChannels[iChan].iState++;
01948| 				}
01949| 				// Control and/or program change...
01950| 				if (g_pMidiChannels[iChan].iChange > 0) {
01951| 					g_pMidiChannels[iChan].iChange = 0;
01952| 					m_pChannelsForm->updateChannel(iChan);
01953| 				}
01954| 			}   // Activity fallback...
01955| 			else if (g_pMidiChannels[iChan].iEvent == 0
01956| 				&& g_pMidiChannels[iChan].iState > 0) {
01957| 				if (--(g_pMidiChannels[iChan].iState) == 0)
01958| 					m_pChannelsForm->setChannelOn(iChan, false);
01959| 			}
01960| 		}
01961| 	}
01962| 
01963| 	// Gain changes?
01964| 	if (m_iGainChanged > 0)
01965| 		updateGain();
01966| 
01967| 	// Reverb changes?
01968| 	if (m_iReverbChanged > 0)
01969| 		updateReverb();
01970| 
01971| 	// Chorus changes?
01972| 	if (m_iChorusChanged > 0)
01973| 		updateChorus();
01974| 
01975| 	// Meter update.
01976| 	if (g_pCurrentEngine && g_pCurrentEngine->bMeterEnabled) {
01977| 		m_ui.OutputMeter->setValue(0, g_pCurrentEngine->fMeterValue[0]);
01978| 		m_ui.OutputMeter->setValue(1, g_pCurrentEngine->fMeterValue[1]);
01979| 	//	m_ui.OutputMeter->refresh();
01980| 		g_pCurrentEngine->fMeterValue[0] = 0.0f;
01981| 		g_pCurrentEngine->fMeterValue[1] = 0.0f;
01982| 	}
01983| 
01984| 	// Register for the next timer slot.
01985| 	QTimer::singleShot(QSYNTH_TIMER_MSECS, this, SLOT(timerSlot()));
01986| }
01987| 
01988| 
01989| // Return the current selected engine.
01990| qsynthEngine *qsynthMainForm::currentEngine (void) const
01991| {
01992| 	return g_pCurrentEngine;
01993| }
01994| 
01995| 
01996| // Start the fluidsynth clone, based on given settings.
01997| bool qsynthMainForm::startEngine ( qsynthEngine *pEngine )
01998| {
01999| 	if (pEngine == nullptr)
02000| 		return false;
02001| 	if (pEngine->pSynth)
02002| 		return true;
02003| 
02004| 	qsynthSetup *pSetup = pEngine->setup();
02005| 	if (pSetup == nullptr)
02006| 		return false;
02007| 
02008| 	// Start realizing settings...
02009| 	pSetup->realize();
02010| 
02011| 	const QString sPrefix  = pEngine->name() + ": ";
02012| 	const QString sElipsis = "...";
02013| 
02014| 	// Create the synthesizer.
02015| 	appendMessages(sPrefix + tr("Creating synthesizer engine") + sElipsis);
02016| 	pEngine->pSynth = ::new_fluid_synth(pSetup->fluid_settings());
02017| 	if (pEngine->pSynth == nullptr) {
02018| 		appendMessagesError(sPrefix
02019| 			+ tr("Failed to create the synthesizer.\n\nCannot continue without it."));
02020| 		return false;
02021| 	}
02022| 
02023| #ifdef QSYNTH_CUSTOM_LOADER
02024| 	// Add special loader to mirror fonts in use by another engine...
02025| 	fluid_sfloader_t *pLoader
02026| 		= (fluid_sfloader_t *) ::malloc(sizeof(fluid_sfloader_t));
02027| 	pLoader->data = (void *) pEngine;
02028| 	pLoader->load = qsynth_sfloader_load;
02029| 	pLoader->free = qsynth_sfloader_free;
02030| 	::fluid_synth_add_sfloader(pEngine->pSynth, pLoader);
02031| 	// Push on to engine list.
02032| 	qsynthEngineNode *pNode = new qsynthEngineNode;
02033| 	pNode->pEngine = pEngine;
02034| 	pNode->pNext   = g_pEngineList;
02035| 	pNode->pPrev   = nullptr;
02036| 	if (g_pEngineList)
02037| 		g_pEngineList->pPrev = pNode;
02038| 	g_pEngineList = pNode;
02039| #endif
02040| 
02041| 	// Load soundfonts...
02042| 	int i = 0;
02043| 	QStringListIterator iter(pSetup->soundfonts);
02044| 	while (iter.hasNext()) {
02045| 		const QString& sFilename = iter.next();
02046| 		// Is it a soundfont file...
02047| 		if (::fluid_is_soundfont(sFilename.toLocal8Bit().data())) {
02048| 			const int iBankOffset = pSetup->bankoffsets[i].toInt();
02049| 			appendMessagesColor(sPrefix +
02050| 				tr("Loading soundfont: \"%1\" (bank offset %2)")
02051| 				.arg(sFilename).arg(iBankOffset) + sElipsis, "#999933");
02052| 			const int iSFID = ::fluid_synth_sfload(
02053| 				pEngine->pSynth, sFilename.toLocal8Bit().data(), 1);
02054| 			if (iSFID < 0)
02055| 				appendMessagesError(sPrefix +
02056| 					tr("Failed to load the soundfont: \"%1\".")
02057| 					.arg(sFilename));
02058| 		#ifdef CONFIG_FLUID_BANK_OFFSET
02059| 			else
02060| 			if (::fluid_synth_set_bank_offset(
02061| 				pEngine->pSynth, iSFID, iBankOffset) < 0) {
02062| 				appendMessagesError(sPrefix +
02063| 					tr("Failed to set bank offset (%1) for soundfont: \"%2\".")
02064| 					.arg(iBankOffset).arg(sFilename));
02065| 			}
02066| 		#endif
02067| 		}
02068| 		++i;
02069| 	}
02070| 
02071| 	// Start the synthesis thread...
02072| 	appendMessages(sPrefix +
02073| 		tr("Creating audio driver (%1)")
02074| 		.arg(pSetup->sAudioDriver) + sElipsis);
02075| 	pEngine->pAudioDriver  = nullptr;
02076| 	pEngine->bMeterEnabled = false;
02077| 	if (m_pOptions->bOutputMeters) {
02078| 		pEngine->pAudioDriver  = ::new_fluid_audio_driver2(
02079| 			pSetup->fluid_settings(), qsynth_process_meters, pEngine);
02080| 		pEngine->bMeterEnabled = (pEngine->pAudioDriver != nullptr);
02081| 	}
02082| 	if (pEngine->pAudioDriver == nullptr)
02083| 		pEngine->pAudioDriver = ::new_fluid_audio_driver2(
02084| 			pSetup->fluid_settings(), qsynth_process, pEngine);
02085| 	if (pEngine->pAudioDriver == nullptr) {
02086| 		appendMessagesError(sPrefix +
02087| 			tr("Failed to create the audio driver (%1).\n\n"
02088| 			"Cannot continue without it.")
02089| 			.arg(pSetup->sAudioDriver));
02090| 		stopEngine(pEngine);
02091| 		return false;
02092| 	}
02093| 
02094| 	// Start the midi router and link it to the synth...
02095| 	if (pSetup->bMidiIn) {
02096| 		// In dump mode, text output is generated for events going into
02097| 		// and out of the router. The example dump functions are put into
02098| 		// the chain before and after the router..
02099| 		appendMessages(sPrefix +
02100| 			tr("Creating MIDI router (%1)")
02101| 			.arg(pSetup->sMidiDriver) + sElipsis);
02102| 		pEngine->pMidiRouter = ::new_fluid_midi_router(
02103| 			pSetup->fluid_settings(), pSetup->bMidiDump
02104| 			? qsynth_dump_postrouter
02105| 			: qsynth_handle_midi_event,
02106| 			(void *) pEngine);
02107| 		if (pEngine->pMidiRouter == nullptr) {
02108| 			appendMessagesError(sPrefix +
02109| 				tr("Failed to create the MIDI input router (%1).\n\n"
02110| 				"No MIDI input will be available.")
02111| 				.arg(pSetup->sMidiDriver));
02112| 		} else {
02113| 		#ifdef CONFIG_FLUID_MIDI_ROUTER
02114| 			::fluid_synth_set_midi_router(pEngine->pSynth, pEngine->pMidiRouter);
02115| 		#endif
02116| 			appendMessages(sPrefix +
02117| 				tr("Creating MIDI driver (%1)")
02118| 				.arg(pSetup->sMidiDriver) + sElipsis);
02119| 			pEngine->pMidiDriver = ::new_fluid_midi_driver(
02120| 				pSetup->fluid_settings(), pSetup->bMidiDump
02121| 				? ::fluid_midi_dump_prerouter
02122| 				: ::fluid_midi_router_handle_midi_event,
02123| 				static_cast<void *> (pEngine->pMidiRouter));
02124| 			if (pEngine->pMidiDriver == nullptr)
02125| 				appendMessagesError(sPrefix +
02126| 					tr("Failed to create the MIDI driver (%1).\n\n"
02127| 					"No MIDI input will be available.")
02128| 					.arg(pSetup->sMidiDriver));
02129| 		}
02130| 	}
02131| 
02132| 	// Run the server, if requested.
02133| 	if (pSetup->bServer) {
02134| 	#ifdef CONFIG_FLUID_SERVER
02135| 		appendMessages(sPrefix + tr("Creating server") + sElipsis);
02136| 	#ifdef CONFIG_NEW_FLUID_SERVER
02137| 		// Create the server now...
02138| 		pEngine->pServer = ::new_fluid_server(
02139| 			pSetup->fluid_settings(), pEngine->pSynth, pEngine->pMidiRouter);
02140| 	#else
02141| 		// Server port must be different for each engine...
02142| 		char szShellPort[] = "shell.port";
02143| 		if (g_iLastShellPort > 0) {
02144| 			g_iLastShellPort++;
02145| 		} else {
02146| 			g_iLastShellPort = 0;
02147| 			::fluid_settings_getint(
02148| 				pSetup->fluid_settings(), szShellPort, &g_iLastShellPort);
02149| 			if (g_iLastShellPort == 0) {
02150| 			#ifdef CONFIG_FLUID_SETTINGS_GETINT_DEFAULT
02151| 				g_iLastShellPort = 0;
02152| 				::fluid_settings_getint_default(
02153| 					pSetup->fluid_settings(), szShellPort, &g_iLastShellPort);
02154| 			#else
02155| 				g_iLastShellPort = ::fluid_settings_getint_default(
02156| 					pSetup->fluid_settings(), szShellPort);
02157| 			#endif
02158| 			}
02159| 		}
02160| 		// Set the (new) server port for this engne...
02161| 		::fluid_settings_setint(
02162| 			pSetup->fluid_settings(), szShellPort, g_iLastShellPort);
02163| 		// Create the server now...
02164| 		pEngine->pServer = ::new_fluid_server(
02165| 			pSetup->fluid_settings(), qsynth_newclient, pEngine);
02166| 	#endif
02167| 		if (pEngine->pServer == nullptr)
02168| 			appendMessagesError(sPrefix +
02169| 				tr("Failed to create the server.\n\n"
02170| 				"Continuing without it."));
02171| 	#else
02172| 		appendMessagesError(sPrefix +
02173| 			tr("Server mode disabled.\n\n"
02174| 			"Continuing without it."));
02175| 	#endif
02176| 	}
02177| 
02178| 	// Make an initial program reset.
02179| 	m_pOptions->loadPreset(pEngine, pSetup->sDefPreset);
02180| 
02181| 	// Show up our efforts, if we're currently selected :)
02182| 	if (pEngine == currentEngine()) {
02183| 		loadPanelSettings(pEngine, true);
02184| 		resetChannelsForm(pEngine, true);
02185| 		stabilizeForm();
02186| 	} else {
02187| 		setEngineReverbOn(pEngine,
02188| 			pSetup->bReverbActive);
02189| 		setEngineChorusOn(pEngine,
02190| 			pSetup->bChorusActive);
02191| 		setEngineGain(pEngine,
02192| 			pSetup->fGain);
02193| 		setEngineReverb(pEngine,
02194| 			pSetup->fReverbRoom,
02195| 			pSetup->fReverbDamp,
02196| 			pSetup->fReverbWidth,
02197| 			pSetup->fReverbLevel);
02198| 		setEngineChorus(pEngine,
02199| 			pSetup->iChorusNr,
02200| 			pSetup->fChorusLevel,
02201| 			pSetup->fChorusSpeed,
02202| 			pSetup->fChorusDepth,
02203| 			pSetup->iChorusType);
02204| 	}
02205| 
02206| 	// All is right.
02207| 	appendMessages(sPrefix + tr("Synthesizer engine started."));
02208| 
02209| 	// Play the midi files, if any...
02210| 	playLoadFiles(pEngine, pSetup->midifiles, false);
02211| 
02212| 	return true;
02213| }
02214| 
02215| 
02216| // Stop the fluidsynth clone.
02217| void qsynthMainForm::stopEngine ( qsynthEngine *pEngine )
02218| {
02219| 	if (pEngine == nullptr)
02220| 		return;
02221| 	if (pEngine->pSynth == nullptr)
02222| 		return;
02223| 
02224| 	qsynthSetup *pSetup = pEngine->setup();
02225| 	if (pSetup == nullptr)
02226| 		return;
02227| 
02228| 	// Only if there's a legal audio driver...
02229| 	if (pEngine->pAudioDriver) {
02230| 		// Before all else save current engine panel settings...
02231| 		if (pEngine == currentEngine())
02232| 			savePanelSettings(pEngine);
02233| 		// Make those settings persist over...
02234| 		m_pOptions->saveSetup(pSetup, pEngine->isDefault()
02235| 			? QString() : pEngine->name());
02236| 	}
02237| 
02238| 	// Flush anything that maybe pending...
02239| 	flushStdoutBuffer();
02240| 
02241| 	const QString sPrefix  = pEngine->name() + ": ";
02242| 	const QString sElipsis = "...";
02243| 
02244| #ifdef CONFIG_FLUID_SERVER
02245| 	// Destroy server.
02246| 	if (pEngine->pServer) {
02247| 	//  Server join is not necessary, causes seg fault when multiple engines.
02248| 	//  appendMessages(sPrefix + tr("Waiting for server to terminate") + sElipsis);
02249| 	//  ::fluid_server_join(pEngine->pServer);
02250| 		appendMessages(sPrefix + tr("Destroying server") + sElipsis);
02251| 		::delete_fluid_server(pEngine->pServer);
02252| 		pEngine->pServer = nullptr;
02253| 	}
02254| #endif
02255| 

(File has more lines. Use 'offset' parameter to read beyond line 2255)
</file>
```
```

```
Tool: grep

**Input:**
```json
{
  "path": "/home/tebillus/repos/qsynth/src",
  "pattern": "startEngine"
}
```
**Output:**
```
Found 7 matches
/home/tebillus/repos/qsynth/src/qsynthMainForm.h:
  Line 73: 	bool startEngine(qsynthEngine *pEngine);
  Line 77: 	void restartEngine(qsynthEngine *pEngine);

/home/tebillus/repos/qsynth/src/qsynthMainForm.cpp:
  Line 1553: 	restartEngine(currentEngine());
  Line 1670: 	restartEngine(pEngine);
  Line 1897: 				startEngine(m_ui.TabBar->engine(iTab));
  Line 1997: bool qsynthMainForm::startEngine ( qsynthEngine *pEngine )
  Line 2389: void qsynthMainForm::restartEngine ( qsynthEngine *pEngine )
```
```

```
Tool: grep

**Input:**
```json
{
  "path": "/home/tebillus/repos/qsynth/src",
  "pattern": "stopEngine"
}
```
**Output:**
```
Found 7 matches
/home/tebillus/repos/qsynth/src/qsynthMainForm.cpp:
  Line 723: 			stopEngine(pEngine);
  Line 1626: 		stopEngine(pEngine);
  Line 2090: 		stopEngine(pEngine);
  Line 2217: void qsynthMainForm::stopEngine ( qsynthEngine *pEngine )
  Line 2379: 			stopEngine(m_ui.TabBar->engine(iTab));
  Line 2412: 		stopEngine(pEngine);

/home/tebillus/repos/qsynth/src/qsynthMainForm.h:
  Line 74: 	void stopEngine(qsynthEngine *pEngine);
```
```

```
Tool: grep

**Input:**
```json
{
  "path": "/home/tebillus/repos/qsynth/src",
  "pattern": "fluid_synth_new"
}
```
**Output:**
```
No files found
```
```

---

## Assistant (Plan · minimax-m2.1-free · 8.5s)

```
Tool: grep

**Input:**
```json
{
  "path": "/home/tebillus/repos/qsynth/src",
  "pattern": "fluid_synth_sfload"
}
```
**Output:**
```
Found 2 matches
/home/tebillus/repos/qsynth/src/qsynthMainForm.cpp:
  Line 1020: 				if (::fluid_synth_sfload(
  Line 2052: 			const int iSFID = ::fluid_synth_sfload(
```
```

```
Tool: grep

**Input:**
```json
{
  "path": "/home/tebillus/repos/qsynth/src",
  "pattern": "setEngineGain|setEngineReverb|setEngineChorus"
}
```
**Output:**
```
Found 25 matches
/home/tebillus/repos/qsynth/src/qsynthMainForm.cpp:
  Line 2187: 		setEngineReverbOn(pEngine,
  Line 2189: 		setEngineChorusOn(pEngine,
  Line 2191: 		setEngineGain(pEngine,
  Line 2193: 		setEngineReverb(pEngine,
  Line 2198: 		setEngineChorus(pEngine,
  Line 2431: void qsynthMainForm::setEngineGain ( qsynthEngine *pEngine, float fGain )
  Line 2442: void qsynthMainForm::setEngineReverbOn ( qsynthEngine *pEngine, bool bActive )
  Line 2451: void qsynthMainForm::setEngineReverb ( qsynthEngine *pEngine,
  Line 2466: void qsynthMainForm::setEngineChorusOn ( qsynthEngine *pEngine, bool bActive )
  Line 2475: void qsynthMainForm::setEngineChorus ( qsynthEngine *pEngine,
  Line 2538: 		setEngineReverbOn(pEngine,
  Line 2540: 		setEngineChorusOn(pEngine,
  Line 2632: 	setEngineReverbOn(pEngine, bActive);
  Line 2653: 	setEngineChorusOn(pEngine, bActive);
  Line 2701: 	setEngineGain(pEngine, fGain);
  Line 2727: 	setEngineReverb(pEngine,
  Line 2756: 	setEngineChorus(pEngine,
  Line 2782: 	setEngineGain(pEngine, fGain);
  Line 2812: 	setEngineReverb(pEngine,
  Line 2844: 	setEngineChorus(pEngine,

/home/tebillus/repos/qsynth/src/qsynthMainForm.h:
  Line 155: 	void setEngineGain(qsynthEngine *pEngine, float fGain);
  Line 156: 	void setEngineReverbOn(qsynthEngine *pEngine, bool bActive);
  Line 157: 	void setEngineReverb(qsynthEngine *pEngine,
  Line 159: 	void setEngineChorusOn(qsynthEngine *pEngine, bool bActive);
  Line 160: 	void setEngineChorus(qsynthEngine *pEngine,
```
```

```
Tool: grep

**Input:**
```json
{
  "path": "/home/tebillus/repos/qsynth/src",
  "pattern": "restartAllEngines"
}
```
**Output:**
```
Found 3 matches
/home/tebillus/repos/qsynth/src/qsynthMainForm.h:
  Line 76: 	void restartAllEngines();

/home/tebillus/repos/qsynth/src/qsynthMainForm.cpp:
  Line 1807: 				restartAllEngines();
  Line 2362: void qsynthMainForm::restartAllEngines (void)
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

---

## Assistant (Plan · minimax-m2.1-free · 22.8s)

## Main Functionalities of Qsynth and Key Functions

**Qsynth** is a Qt-based GUI front-end for FluidSynth software synthesizer. Here are its main functionalities and how they're implemented:

### 1. **SoundFont Loading & Management**
- **Function**: `qsynthMainForm::startEngine()` - Line 1997 in `qsynthMainForm.cpp`
- **Key operations**:
  - Line 2016: Creates synthesizer with `::new_fluid_synth()`
  - Line 2052: Loads SoundFonts with `::fluid_synth_sfload()`
  - Line 2041-2069: Iterates through SoundFont list and loads each file
- Also see: `playLoadFiles()` - Line 994 for runtime SoundFont loading

### 2. **Audio Driver Management**
- **Function**: `qsynthMainForm::startEngine()` - Line 1997 in `qsynthMainForm.cpp`
- **Key operations**:
  - Line 2071-2092: Creates audio driver with `::new_fluid_audio_driver2()`
  - Line 2078-20784: Supports both meter-enabled and standard audio drivers
  - Configured in `qsynthSetup::realize()` - Line 62 in `qsynthSetup.cpp`
  - Lines 111-127: Sets audio driver and device parameters

### 3. **MIDI Input & Router Setup**
- **Function**: `qsynthMainForm::startEngine()` - Line 1997 in `qsynthMainForm.cpp`
- **Key operations**:
  - Line 2094-2130: Creates MIDI router and driver
  - Line 2102: `::new_fluid_midi_router()`
  - Line 2119: `::new_fluid_midi_driver()`
  - Lines 2097-2106: Handles MIDI event routing with callbacks

### 4. **Engine Control (Start/Stop/Restart)**
- **Start**: `qsynthMainForm::startEngine()` - Line 1997 in `qsynthMainForm.cpp`
- **Stop**: `qsynthMainForm::stopEngine()` - Line 2217 in `qsynthMainForm.cpp`
- **Restart**: `qsynthMainForm::restartEngine()` - Line 2389 in `qsynthMainForm.cpp`
- **Restart All**: `qsynthMainForm::restartAllEngines()` - Line 2362 in `qsynthMainForm.cpp`

### 5. **Synthesis Parameters (Reverb, Chorus, Gain)**
- **Gain control**: `qsynthMainForm::setEngineGain()` - Line 2431 in `qsynthMainForm.cpp`
- **Reverb control**: `qsynthMainForm::setEngineReverb()` - Line 2451 in `qsynthMainForm.cpp`
- **Reverb on/off**: `qsynthMainForm::setEngineReverbOn()` - Line 2442 in `qsynthMainForm.cpp`
- **Chorus control**: `qsynthMainForm::setEngineChorus()` - Line 2475 in `qsynthMainForm.cpp`
- **Chorus on/off**: `qsynthMainForm::setEngineChorusOn()` - Line 2466 in `qsynthMainForm.cpp`

### 6. **Multiple Engine Support**
- **Engine creation**: `qsynthMainForm::newEngine()` - Line 1558 in `qsynthMainForm.cpp`
- **Engine deletion**: `qsynthMainForm::deleteEngine()` - Line 1600 in `qsynthMainForm.cpp`
- **Engine tab management**: `qsynthEngine` class in `qsynthEngine.h/cpp`

### 7. **SoundFont Configuration**
- **Settings realization**: `qsynthSetup::realize()` - Line 62 in `qsynthSetup.cpp`
- **Configuration loading**: `qsynthEngine` constructor - Line 30 in `qsynthEngine.cpp`

### 8. **Main Application Entry Point**
- **Main function**: `main()` - Line 569 in `qsynth.cpp`
- **Application setup**: `qsynthApplication` constructor - Line 115 in `qsynth.cpp`
- **Single instance check**: `qsynthApplication::setup()` - Line 246 in `qsynth.cpp`

### 9. **Real-time Parameter Updates**
- **Timer callback**: `qsynthMainForm::timerSlot()` - Line 1888 in `qsynthMainForm.cpp`
- **UI updates**: `qsynthMainForm::stabilizeForm()` - Line 1445 in `qsynthMainForm.cpp`
- **MIDI activity monitoring**: Lines 1901-1961 in `qsynthMainForm.cpp`

### 10. **Settings Persistence**
- **Load settings**: `qsynthOptions::loadSetup()` and related methods
- **Save settings**: `qsynthOptions::saveSetup()` 
- **Widget geometry**: `qsynthOptions::loadWidgetGeometry()` / `saveWidgetGeometry()`

These functions work together to provide the complete GUI interface for controlling FluidSynth, managing multiple synthesizer engines, loading SoundFonts, and real-time audio synthesis control.

---

