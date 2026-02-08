# =============================================================================
# Union Dash - Search Overlay Component
# =============================================================================
#
# The Dash is a fullscreen translucent overlay that appears when the
# user presses the Super key. It provides:
#   - Application search (fuzzy matching across all installed apps)
#   - File search (via Baloo, when enabled)
#   - Lens switching (Apps, Files, Music tabs)
#
# Built with QML for smooth animations (fade in/out, result transitions).
# The search backend runs in C++ for performance with large app databases.
#
# Runs as: union-dash
# =============================================================================

dash_sources = files(
  'src/main.cpp',
  'src/DashBackend.cpp',
  'src/Lenses.cpp',
)

dash_headers = files(
  'src/DashBackend.h',
  'src/Lenses.h',
)

dash_moc = qt6_mod.compile_moc(
  headers : dash_headers,
  dependencies : [qt6_core_dep, qt6_qml_dep],
)

# Compile QML resources into the binary
dash_resources = qt6_mod.compile_resources(
  name : 'dash_resources',
  sources : files('resources.qrc'),
)

dash_deps = [
  qt6_core_dep,
  qt6_gui_dep,
  qt6_qml_dep,
  qt6_quick_dep,
  qt6_dbus_dep,
  kglobalaccel_dep,    # Register Super key globally
  libunion_dep,
]

# Optional: Baloo for file search lens
if baloo_dep.found()
  dash_deps += baloo_dep
endif

executable(
  'union-dash',
  dash_sources,
  dash_moc,
  dash_resources,
  dependencies : dash_deps,
  include_directories : [config_inc],
  install : true,
  install_dir : bindir,
)

# Install QML files to data directory as fallback
install_subdir(
  'qml',
  install_dir : join_paths(union_datadir, 'dash'),
)
