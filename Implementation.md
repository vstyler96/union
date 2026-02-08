# Union Desktop - Implementation Plan

**Version:** 0.1.0 "Maverick"  
**Target:** Unity 10.10-inspired desktop environment  
**Stack:** Qt6 + KDE Frameworks + C++17  
**Platform:** Arch Linux + KDE Plasma (shared session support)

---

## 🎯 Project Goals

- **Layout/Functionality:** Faithful recreation of Unity 10.10 experience
- **Visuals:** Modern, polished (not pixel-perfect retro)
- **Shortcuts:** Exact Unity keyboard shortcuts
- **Integration:** Seamless KWallet/KWin sharing with Plasma
- **Performance:** Lightweight, responsive on modern hardware

---

## 📋 Project Structure
```
union-desktop/
├── CMakeLists.txt                 # Root build configuration
├── README.md
├── LICENSE
├── docs/
│   ├── BUILDING.md
│   ├── DESIGN.md                  # UI/UX decisions
│   └── SHORTCUTS.md               # Keyboard shortcuts reference
├── session/
│   ├── union.desktop              # Display manager entry
│   └── union-session              # Session startup script
├── panel/                         # Top panel component
│   ├── CMakeLists.txt
│   └── src/
│       ├── main.cpp
│       ├── UnionPanel.h/.cpp
│       ├── AppMenu.h/.cpp         # Global menu integration
│       ├── Indicators.h/.cpp      # System indicators
│       └── Clock.h/.cpp
├── launcher/                      # Left sidebar component
│   ├── CMakeLists.txt
│   ├── src/
│   │   ├── main.cpp
│   │   └── LauncherBackend.cpp   # C++ backend
│   ├── qml/
│   │   ├── Launcher.qml
│   │   ├── AppIcon.qml
│   │   └── Quicklist.qml
│   └── resources.qrc
├── dash/                          # Search overlay (Super key)
│   ├── CMakeLists.txt
│   ├── src/
│   │   ├── main.cpp
│   │   ├── DashBackend.cpp       # Search logic
│   │   └── Lenses.cpp            # Apps/Files lenses
│   └── qml/
│       ├── Dash.qml
│       └── SearchResults.qml
├── libunion/                      # Shared utilities
│   ├── CMakeLists.txt
│   └── src/
│       ├── DesktopFileParser.cpp # .desktop file handling
│       ├── DBusUtils.cpp
│       └── ThemeManager.cpp
└── resources/
    ├── icons/
    ├── themes/
    └── sounds/
```

---

## 🏗️ Development Phases

### **Phase 0: Qt Bootcamp** (Weeks 1-2) ✅ CURRENT

**Goal:** Learn Qt basics before building Union Desktop

#### Mini-Projects:
1. ✅ **Hello Qt Widget** (1 day)
   - Basic QWidget with button
   - Understand signals/slots
   
2. ✅ **Panel Dummy** (2-3 days) - **DONE**
   - Top panel with logo, clock, menu
   - Window manager integration (dock hints)
   - QSS styling
   
3. **Sidebar Prototype** (3-4 days)
   - QML ListView with hardcoded apps
   - Hover effects
   - Click handlers
   
4. **D-Bus Communication** (2-3 days)
   - Two apps talking via D-Bus
   - Understanding Qt D-Bus module

#### Deliverables:
- ✅ Compiled panel running on Plasma
- [ ] Basic QML understanding
- [ ] CMake proficiency
- [ ] Debugging workflow established

---

### **Phase 1: MVP - Core Components** (Weeks 3-8)

**Goal:** Panel + Launcher + Session working together

#### Week 3-4: Panel v1.0

**Features:**
- [x] Basic panel structure (DONE)
- [ ] **System Tray integration**
```cpp
  // Use QSystemTrayIcon for notifications
  // Or KDE's StatusNotifierItem
```
- [ ] **Application Menu (AppMenu)**
  - Use `libdbusmenu-qt6`
  - Show active window's menu in panel
  - Fallback for apps without AppMenu
  
- [ ] **System Indicators:**
  - Sound (volume control)
  - Network (WiFi/Ethernet status)
  - Battery (on laptops)
  - User session menu (lock/logout/shutdown)
  
- [ ] **Clock improvements:**
  - Click → calendar dropdown
  - Time/date settings access

**Technical Tasks:**
```bash
# Dependencies to add
sudo pacman -S libdbusmenu-qt6 networkmanager-qt

# Files to create
panel/src/AppMenu.cpp
panel/src/indicators/SoundIndicator.cpp
panel/src/indicators/NetworkIndicator.cpp
panel/src/indicators/PowerIndicator.cpp
panel/src/widgets/CalendarPopup.cpp
```

**Testing:**
- Panel appears on all monitors
- Indicators update in real-time
- AppMenu shows current window's menu
- No crashes when apps close

---

#### Week 5-6: Launcher v1.0

**Features:**
- [ ] **Vertical sidebar (QML)**
  - 64px width
  - Autohide behavior (peek 4px when hidden)
  - Smooth animations (200ms)
  
- [ ] **App Icon Management:**
  - Parse `/usr/share/applications/*.desktop`
  - Show pinned apps
  - Show running apps with "dot" indicator
  - Drag & drop to reorder
  
- [ ] **Quicklists (right-click menus):**
  - From .desktop `Actions=` field
  - Common actions (New Window, etc.)
  
- [ ] **Launcher shortcuts:**
  - `Super + [1-9]` → Launch app at position N
  - `Alt + F1` → Focus launcher (keyboard navigation)

**Files to create:**
```
launcher/qml/Launcher.qml
launcher/qml/AppIcon.qml
launcher/qml/Quicklist.qml
launcher/src/LauncherModel.cpp      # QAbstractListModel
launcher/src/DesktopFileWatcher.cpp # Monitor .desktop changes
libunion/src/DesktopFileParser.cpp  # Parse .desktop files
```

**QML Example Structure:**
```qml
// Launcher.qml
Rectangle {
    id: root
    width: 64
    height: Screen.height
    
    property bool visible: mouseArea.containsMouse || pinned
    
    x: visible ? 0 : -width + 4
    
    Behavior on x {
        NumberAnimation { duration: 200; easing.type: Easing.OutQuad }
    }
    
    ListView {
        model: LauncherModel  // C++ backend
        delegate: AppIcon {}
    }
}
```

**Testing:**
- Apps launch on click
- Running apps show indicator
- Quicklists appear on right-click
- Keyboard shortcuts work
- Smooth show/hide animation

---

#### Week 7-8: Session Integration

**Features:**
- [ ] **union-session script:**
  - Start KWin (shared with Plasma)
  - Launch panel + launcher
  - Set environment variables
  - Handle component crashes (restart)
  
- [ ] **Display Manager entry:**
  - `union.desktop` in `/usr/share/xsessions/`
  - Show "Union Desktop" in SDDM/GDM login
  
- [ ] **KDE Integration:**
  - Use KWallet (same passwords as Plasma)
  - Use Baloo (same file index)
  - Use KGlobalAccel (register shortcuts)
  
- [ ] **Settings persistence:**
  - Save pinned apps to `~/.config/union/launcher.conf`
  - Save panel configuration
  - Use QSettings or KConfig

**Files to create:**
```
session/union.desktop
session/union-session
session/union-crash-handler
libunion/src/ConfigManager.cpp
```

**union-session example:**
```bash
#!/bin/bash
export DESKTOP_SESSION=union
export XDG_CURRENT_DESKTOP=Union

# Use Plasma's KWin
kwin_x11 --replace &
KWIN_PID=$!

# Union components
union-panel &
PANEL_PID=$!

union-launcher &
LAUNCHER_PID=$!

# Wait and monitor
wait $KWIN_PID $PANEL_PID $LAUNCHER_PID
```

**Testing:**
- Login from display manager works
- KWallet doesn't ask for password again
- Shortcuts registered globally
- Components restart on crash
- Logout/shutdown works

---

### **Phase 2: Dash & Search** (Weeks 9-14)

**Goal:** Implement Super key overlay with app/file search

#### Week 9-10: Dash UI

**Features:**
- [ ] **Fullscreen overlay (QML):**
  - Blur background (compositor effect)
  - Appears on `Super` key
  - Dismisses on `Esc` or click outside
  
- [ ] **Search input:**
  - Large centered search box
  - Type-to-search (no click needed)
  - Clear button
  
- [ ] **Results grid:**
  - Show apps by default (no search)
  - Update as user types
  - Arrow keys to navigate
  - Enter to launch first result

**Files to create:**
```
dash/qml/Dash.qml
dash/qml/SearchBox.qml
dash/qml/ResultsGrid.qml
dash/qml/ResultItem.qml
dash/src/DashBackend.cpp
```

**Technical:**
```cpp
// Register Super key globally
KGlobalAccel::self()->setShortcut(
    showDashAction,
    QList<QKeySequence>() << Qt::Key_Meta
);
```

**Testing:**
- Super key shows/hides dash
- Typing filters results instantly
- Keyboard navigation works
- Launching apps works
- Performance with 500+ apps

---

#### Week 11-12: Search Lenses

**Features:**
- [ ] **Applications Lens:**
  - Search installed apps (.desktop files)
  - Fuzzy matching (typos tolerated)
  - Rank by usage frequency
  
- [ ] **Files Lens:**
  - Use Baloo for indexing
  - Search recent files
  - Search by name/content
  - Show file previews
  
- [ ] **Lens Switcher:**
  - Tabs at top: [Apps] [Files] [Music]
  - Click to switch, or Ctrl+Tab
  
- [ ] **Search History:**
  - Remember recent searches
  - Arrow up/down in search box

**Files to create:**
```
dash/src/lenses/ApplicationsLens.cpp
dash/src/lenses/FilesLens.cpp
dash/src/SearchEngine.cpp          # Fuzzy matching
libunion/src/UsageTracker.cpp      # Track app launches
```

**Dependencies:**
```bash
sudo pacman -S baloo  # Already installed with Plasma
```

**Testing:**
- Apps found even with typos
- Files indexed in real-time
- Recent files appear first
- Switching lenses is smooth

---

#### Week 13-14: Dash Polish

**Features:**
- [ ] **Animations:**
  - Fade in/out (150ms)
  - Results slide up when appearing
  - Selected item highlight animation
  
- [ ] **Previews:**
  - Hover over app → show description
  - Show app screenshot (if available)
  
- [ ] **Actions:**
  - Right-click on result → quicklist
  - Drag result to launcher to pin

**Testing:**
- Animations are smooth (60fps)
- No lag when typing
- Previews load async
- Memory usage reasonable

---

### **Phase 3: Advanced Features** (Weeks 15-20)

#### Week 15-16: HUD (Heads-Up Display)

**Goal:** `Alt` key to search application menus

**Features:**
- [ ] **Menu scraping:**
  - Read active window's menu via D-Bus
  - Index all menu items
  
- [ ] **Search overlay:**
  - Similar to Dash but smaller
  - Search menu items by name
  - Execute menu action on Enter
  
- [ ] **Keyboard shortcuts shown:**
  - Display shortcut next to item
  - Example: "Save... Ctrl+S"

**Unity HUD behavior:**
```
User presses Alt
→ Small search box appears
→ Types "save"
→ Shows: "File → Save", "File → Save As..."
→ Enter executes menu action
```

**This is HARD:** Menu introspection via D-Bus is complex. Consider optional.

---

#### Week 17-18: Window Management

**Features:**
- [ ] **Spread (Show all windows):**
  - `Super + W` or `Super + S`
  - Tile all windows
  - Click or type to select
  
- [ ] **Workspace switcher:**
  - `Super + S` alternative view
  - Show workspaces in grid
  - Drag windows between workspaces

**Implementation:**
- Use KWin's D-Bus interface
- Or implement basic version with X11/Wayland

---

#### Week 19-20: Customization & Settings

**Features:**
- [ ] **Union Settings app:**
  - Panel configuration (height, position)
  - Launcher configuration (size, autohide delay)
  - Shortcuts customization
  - Theme selection
  
- [ ] **Theming:**
  - Light/Dark mode
  - Accent color picker
  - Custom panel transparency

**Files to create:**
```
settings/
├── CMakeLists.txt
├── qml/
│   ├── SettingsWindow.qml
│   ├── pages/
│   │   ├── PanelSettings.qml
│   │   ├── LauncherSettings.qml
│   │   └── AppearanceSettings.qml
└── src/
    └── SettingsBackend.cpp
```

---

### **Phase 4: Polish & Release** (Weeks 21-24)

#### Week 21-22: Bug Fixes & Performance

**Tasks:**
- [ ] Memory leak hunting (Valgrind)
- [ ] CPU profiling (perf, hotspot)
- [ ] Fix all crashes
- [ ] Improve startup time
- [ ] Reduce memory footprint

**Tools:**
```bash
# Memory leaks
valgrind --leak-check=full ./panel/union-panel

# CPU profiling
perf record ./panel/union-panel
perf report

# QML profiling
QML_PROFILER_ENABLED=1 ./dash/union-dash
```

---

#### Week 23: Documentation

**Tasks:**
- [ ] **README.md:**
  - Screenshots/GIFs
  - Feature list
  - Installation instructions
  
- [ ] **BUILDING.md:**
  - Dependencies
  - Build steps
  - Troubleshooting
  
- [ ] **SHORTCUTS.md:**
  - All keyboard shortcuts
  - Comparison with Unity 10.10
  
- [ ] **DESIGN.md:**
  - Architecture decisions
  - Why Qt over GTK
  - Component communication

---

#### Week 24: Release v0.1.0

**Tasks:**
- [ ] Create GitHub release
- [ ] AUR package (`union-desktop-git`)
- [ ] Post to r/unixporn
- [ ] Post to Phoronix forums
- [ ] Blog post announcement

**Release checklist:**
- [ ] All components compile without warnings
- [ ] No crashes in 1-hour testing session
- [ ] Installation script works on clean Arch install
- [ ] Screenshots/video demo ready
- [ ] License file included (GPL-3.0?)

---

## 🎯 Feature Parity with Unity 10.10

### Must-Have (v0.1.0):
- [x] Panel at top (DONE)
- [ ] Launcher sidebar with autohide
- [ ] Super key → Dash
- [ ] App search in Dash
- [ ] Super + [1-9] shortcuts
- [ ] System indicators (sound, network, power)
- [ ] Session integration (login/logout)

### Nice-to-Have (v0.2.0):
- [ ] AppMenu in panel
- [ ] File search in Dash
- [ ] Quicklists
- [ ] Window spread (Super + W)
- [ ] Settings GUI

### Optional (v0.3.0+):
- [ ] HUD (Alt for menu search)
- [ ] Lenses API (extensible)
- [ ] Workspace switcher
- [ ] Notifications (notify-osd style)

---

## 🛠️ Technical Decisions

### Why Qt over GTK?

1. **Better C++ integration** - Modern C++17 support
2. **QML for UI** - Declarative, great for animations
3. **KDE integration** - Already using Plasma (KWin, KWallet)
4. **Wayland future** - Qt6 has better Wayland support
5. **Performance** - QML is hardware-accelerated

### Why not fork MATE/Unity7?

1. **GTK2 is dead** - Unity7 uses deprecated stack
2. **Learning opportunity** - Building from scratch teaches more
3. **Modern base** - Qt6 + Wayland-ready from day 1
4. **Cleaner code** - No legacy baggage

### Architecture Philosophy

- **Modular:** Panel, Launcher, Dash are separate processes
- **D-Bus communication:** Components talk via D-Bus
- **Crash-resistant:** One component crash doesn't kill session
- **Reusable:** `libunion` can be used by third-party apps

---

## 📦 Dependencies

### Build Time:
```bash
sudo pacman -S --needed \
    qt6-base qt6-declarative qt6-svg qt6-tools \
    cmake ninja gcc \
    extra-cmake-modules \
    kwindowsystem kglobalaccel kwallet \
    libdbusmenu-qt6 \
    baloo networkmanager-qt
```

### Runtime:
```bash
sudo pacman -S --needed \
    kwin \
    qt6-wayland \
    xdg-desktop-portal-kde \
    polkit-kde-agent
```

---

## 🧪 Testing Strategy

### Unit Tests:
- [ ] DesktopFileParser (parse all formats correctly)
- [ ] SearchEngine (fuzzy matching accuracy)
- [ ] ConfigManager (read/write settings)

### Integration Tests:
- [ ] Panel + Launcher communication
- [ ] Dash appears on Super key
- [ ] Apps launch from launcher
- [ ] Settings persist across sessions

### Manual Tests:
- [ ] Run for 8 hours without crash
- [ ] Test on fresh Arch install
- [ ] Test on HiDPI display
- [ ] Test with 500+ apps installed

---

## 🐛 Known Challenges

### Technical:
1. **AppMenu over D-Bus** - Complex protocol, many edge cases
2. **HUD implementation** - Menu introspection is fragile
3. **Wayland support** - Some X11-specific code needs porting
4. **Multi-monitor** - Panel on all screens, launcher on primary only

### Design:
1. **Balancing fidelity vs. modernization**
2. **Theming without breaking Unity feel**
3. **Performance with large app lists**

---

## 📚 Learning Resources

### Qt:
- Official docs: https://doc.qt.io/qt-6/
- Qt Creator examples (built-in)
- KDAB blog: https://www.kdab.com/category/blogs/

### KDE:
- Techbase: https://techbase.kde.org/
- API docs: https://api.kde.org/
- Plasma source: https://invent.kde.org/plasma

### Reference Code:
- LXQt Panel: https://github.com/lxqt/lxqt-panel
- Unity 7 (legacy): https://code.launchpad.net/unity
- MATE Panel: https://github.com/mate-desktop/mate-panel

---

## 🚀 Getting Started (Next Steps)

### Today:
1. ✅ Setup project structure
2. ✅ Compile panel dummy
3. [ ] Test panel in Xephyr

### This Week:
4. [ ] Add system tray to panel
5. [ ] Create launcher QML prototype
6. [ ] Setup CI/CD (GitHub Actions)

### This Month:
7. [ ] Complete Phase 1 (Panel + Launcher + Session)
8. [ ] Create demo video
9. [ ] Get first beta testers

---

## 💬 Community & Feedback

### Channels:
- GitHub: `yourusername/union-desktop`
- Matrix: `#union-desktop:matrix.org` (create room)
- Subreddit: r/uniondesktop (or post to r/unixporn)

### Contributing:
- Accepting PRs after v0.1.0
- Focus areas: Wayland support, HiDPI, translations
- Code style: Follow Qt conventions

---

## 📝 Notes

### Design Inspirations:
- Unity 10.10 (Maverick Meerkat) - Primary
- macOS dock behavior - Autohide inspiration
- GNOME 2 - Menu structure
- Elementary OS - Polish and animations

### Why "Union Desktop"?
- Reference to Unity (union = unity)
- Represents union of classic + modern
- Unique enough to avoid trademark issues

---

**Last Updated:** 2026-02-06  
**Status:** Phase 0 (Bootcamp) - Panel Dummy Complete ✅  
**Next Milestone:** Launcher v1.0  

---

*"From 2GB of RAM and Wifislax... to building the desktop of our dreams."* 🚀