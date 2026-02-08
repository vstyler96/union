# =============================================================================
# Union Panel - Top Panel Component
# =============================================================================
#
# The panel sits at the top of the screen and contains:
#   - Application menu (global menu bar from active window)
#   - System indicators (sound, network, battery, clock)
#   - Window title display
#
# This is a Qt Widgets-based component (not QML) because the panel
# is primarily a traditional widget layout with menus and buttons.
# It runs as a standalone binary: union-panel
#
# =============================================================================

panel_sources = files(
  'src/main.cpp',
  'src/UnionPanel.cpp',
  'src/AppMenu.cpp',
  'src/Indicators.cpp',
  'src/Clock.cpp',
)

panel_headers = files(
  'src/UnionPanel.h',
  'src/AppMenu.h',
  'src/Indicators.h',
  'src/Clock.h',
)

# MOC processing for Qt signal/slot support
panel_moc = qt6_mod.compile_moc(
  headers : panel_headers,
  dependencies : [qt6_widgets_dep, qt6_dbus_dep],
)

# Core dependencies that the panel always needs
panel_deps = [
  qt6_core_dep,
  qt6_gui_dep,
  qt6_widgets_dep,
  qt6_dbus_dep,
  kwindowsystem_dep,     # For window tracking and panel strut
  kglobalaccel_dep,       # For system-wide keyboard shortcuts
  libunion_dep,           # Shared utilities (theme, desktop files, dbus)
]

# Optional: SVG icon support for crisp rendering at any DPI
if qt6_svg_dep.found()
  panel_deps += qt6_svg_dep
endif

# Optional: NetworkManager indicator
if networkmanager_qt_dep.found()
  panel_deps += networkmanager_qt_dep
endif

# Build the panel binary
panel_exe = executable(
  'union-panel',
  panel_sources,
  panel_moc,
  dependencies : panel_deps,
  include_directories : [config_inc],
  install : true,
  install_dir : bindir,
)
