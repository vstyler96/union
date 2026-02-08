# =============================================================================
# Union Launcher - Left Sidebar Component
# =============================================================================
#
# The launcher is a vertical sidebar on the left edge of the screen,
# displaying pinned and running application icons. It uses QML for
# smooth animations (autohide, hover effects, drag-to-reorder).
#
# Key behaviors:
#   - 64px wide when visible
#   - Autohides to a 4px peek strip
#   - Shows running app indicators (dots)
#   - Right-click for quicklists (desktop actions)
#   - Super+[1-9] launches apps by position
#
# Runs as: union-launcher
# =============================================================================

launcher_sources = files(
  'src/main.cpp',
  'src/LauncherBackend.cpp',
)

launcher_headers = files(
  'src/LauncherBackend.h',
)

# MOC for the C++ backend that exposes data to QML
launcher_moc = qt6_mod.compile_moc(
  headers : launcher_headers,
  dependencies : [qt6_core_dep, qt6_qml_dep],
)

# Compile QML resources into the binary using Qt's resource system.
# This embeds the QML files so they don't need to be installed separately.
launcher_resources = qt6_mod.compile_resources(
  name : 'launcher_resources',
  sources : files('resources.qrc'),
)

launcher_deps = [
  qt6_core_dep,
  qt6_gui_dep,
  qt6_qml_dep,
  qt6_quick_dep,
  qt6_dbus_dep,
  kwindowsystem_dep,   # Track running applications
  kglobalaccel_dep,     # Super+N shortcuts
  libunion_dep,
]

executable(
  'union-launcher',
  launcher_sources,
  launcher_moc,
  launcher_resources,
  dependencies : launcher_deps,
  include_directories : [config_inc],
  install : true,
  install_dir : bindir,
)

# Install QML files to the data directory as a fallback if not using
# the compiled-in resource version.
install_subdir(
  'qml',
  install_dir : join_paths(union_datadir, 'launcher'),
)
