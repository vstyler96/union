# =============================================================================
# libunion - Shared Utility Library
# =============================================================================
#
# This library provides common functionality used by all Union Desktop
# components. By centralizing shared code here, we avoid duplication and
# ensure consistent behavior across panel, launcher, and dash.
#
# Contents:
#   - DesktopFileParser : Parses .desktop files from /usr/share/applications/
#   - DBusUtils         : Helpers for D-Bus inter-component communication
#   - ThemeManager      : Manages themes, accent colors, and dark/light mode
#
# This is built as a shared library so all components link against it.
# =============================================================================

libunion_sources = files(
  'src/DesktopFileParser.cpp',
  'src/DBusUtils.cpp',
  'src/ThemeManager.cpp',
)

libunion_headers = files(
  'src/DesktopFileParser.h',
  'src/DBusUtils.h',
  'src/ThemeManager.h',
)

# Process Qt MOC (Meta-Object Compiler) for headers that use Q_OBJECT.
# MOC generates the meta-object code needed for signals/slots and
# Qt's introspection system.
libunion_moc = qt6_mod.compile_moc(
  headers : libunion_headers,
  dependencies : [qt6_core_dep, qt6_dbus_dep],
)

# Build as a shared library so all components can link against it
# without duplicating the code in each binary.
libunion = shared_library(
  'union',
  libunion_sources,
  libunion_moc,
  dependencies : [
    qt6_core_dep,
    qt6_gui_dep,
    qt6_dbus_dep,
  ],
  include_directories : [config_inc],
  install : true,
  install_dir : libdir,
  # SO version for ABI compatibility tracking
  version : meson.project_version(),
  soversion : '0',
)

# Create a dependency object that other subprojects can use to link
# against libunion. This bundles the include path and link flags together.
libunion_dep = declare_dependency(
  link_with : libunion,
  include_directories : include_directories('src'),
  dependencies : [qt6_core_dep, qt6_gui_dep, qt6_dbus_dep],
)

# Install public headers for potential third-party use
install_headers(
  libunion_headers,
  subdir : 'union',
)
