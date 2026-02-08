# =============================================================================
# Union Desktop - Root Meson Build Configuration
# =============================================================================
#
# Union Desktop is a Unity 10.10-inspired desktop environment built on
# Qt6 + KDE Frameworks + C++17. It targets Arch Linux with KDE Plasma
# session sharing support.
#
# Components:
#   - panel/     : Top panel (union-panel binary)
#   - launcher/  : Left sidebar with app icons (union-launcher binary)
#   - dash/      : Fullscreen search overlay (union-dash binary)
#   - libunion/  : Shared library for common utilities
#
# Build instructions:
#   meson setup builddir
#   meson compile -C builddir
#   meson install -C builddir
#
# =============================================================================

project(
  'union-desktop',
  'cpp',
  version : '0.1.0',
  license : 'GPL-2.0-only',
  meson_version : '>= 1.0.0',
  default_options : [
    # Use C++17 as required by KDE Frameworks 6 and modern Qt6
    'cpp_std=c++17',
    # Release build with debug info by default for development
    'buildtype=debugoptimized',
    # Treat compiler warnings seriously during development
    'warning_level=2',
  ],
)

# =============================================================================
# Compiler Configuration
# =============================================================================

cpp = meson.get_compiler('cpp')

# Additional warning flags beyond what Meson's warning_level provides.
# These catch common C++ mistakes that the default set misses.
extra_warnings = cpp.get_supported_arguments([
  '-Wextra',
  '-Wpedantic',
  '-Wno-unused-parameter',    # Qt MOC generates unused params
  '-Wshadow',                 # Catch variable shadowing bugs early
  '-Wformat=2',               # Stricter printf/format checking
])

add_project_arguments(extra_warnings, language : 'cpp')

# GCC 15+ with Qt6 requires position-independent code for executables
# to avoid "copy relocation against non-copyable protected symbol" errors.
# Qt6 marks some symbols as protected in shared libraries, which is
# incompatible with non-PIE executables under GCC 15's stricter linker.
add_project_arguments(cpp.get_supported_arguments(['-fPIC']), language : 'cpp')
add_project_link_arguments(cpp.get_supported_link_arguments(['-fPIE']), language : 'cpp')

# =============================================================================
# Qt6 Dependencies
# =============================================================================
# Qt6 is the primary UI toolkit. We use:
#   - Qt6Core      : Fundamental non-GUI classes (signals/slots, containers)
#   - Qt6Gui       : GUI primitives (windows, images, fonts)
#   - Qt6Widgets   : Classic widget-based UI (used by panel)
#   - Qt6DBus      : D-Bus IPC for inter-component communication
#   - Qt6Qml       : QML engine (used by launcher and dash)
#   - Qt6Quick      : Qt Quick for QML-based UIs
#   - Qt6Svg       : SVG icon rendering support

qt6_core_dep    = dependency('Qt6Core',    method : 'pkg-config', required : true)
qt6_gui_dep     = dependency('Qt6Gui',     method : 'pkg-config', required : true)
qt6_widgets_dep = dependency('Qt6Widgets', method : 'pkg-config', required : true)
qt6_dbus_dep    = dependency('Qt6DBus',    method : 'pkg-config', required : true)
qt6_qml_dep     = dependency('Qt6Qml',    method : 'pkg-config', required : get_option('enable_launcher') or get_option('enable_dash'))
qt6_quick_dep   = dependency('Qt6Quick',   method : 'pkg-config', required : get_option('enable_launcher') or get_option('enable_dash'))
qt6_svg_dep     = dependency('Qt6Svg',     method : 'pkg-config', required : false)

# Qt6 MOC/RCC/UIC tool wrappers - Meson has built-in Qt6 module support
qt6_mod = import('qt6')

# =============================================================================
# KDE Frameworks 6 Dependencies
# =============================================================================
# KDE Frameworks provide deep desktop integration:
#   - KWindowSystem  : Window management (taskbar, active window tracking)
#   - KGlobalAccel   : System-wide keyboard shortcuts (Super key, etc.)
#   - KWallet        : Credential storage (shared with Plasma session)
#   - KConfig        : Configuration file management

# KDE Frameworks packages may provide pkg-config, CMake config, or both.
# We omit the method parameter so Meson auto-detects the best available
# method (tries pkg-config first, then falls back to cmake).
kwindowsystem_dep = dependency('KF6WindowSystem', required : true)
kglobalaccel_dep  = dependency('KF6GlobalAccel',  required : true)

# KWallet is optional - some users may not need credential sharing
kwallet_dep = dependency('KF6Wallet', required : get_option('enable_kwallet'))

# KConfig for settings persistence
kconfig_dep = dependency('KF6Config', required : false)

# =============================================================================
# Additional Dependencies
# =============================================================================

# NetworkManagerQt for network indicator in the panel
networkmanager_qt_dep = dependency(
  'KF6NetworkManagerQt',
  required : get_option('enable_network_indicator'),
)

# Baloo for file search in the Dash component
baloo_dep = dependency(
  'KF6Baloo',
  required : get_option('enable_file_search'),
)

# =============================================================================
# Install Paths
# =============================================================================
# Standard FHS-compliant install locations.
# Meson provides sensible defaults (prefix=/usr/local) but these can be
# overridden at configure time with -Dprefix=/usr etc.

prefix = get_option('prefix')
bindir = join_paths(prefix, get_option('bindir'))
datadir = join_paths(prefix, get_option('datadir'))
libdir = join_paths(prefix, get_option('libdir'))

# Union-specific data directory for resources (icons, themes, sounds)
union_datadir = join_paths(datadir, 'union-desktop')

# Session file install locations
sessions_dir = join_paths(datadir, 'xsessions')

# =============================================================================
# Configuration Summary Header
# =============================================================================

# Pass build-time configuration to source code via config.h
conf_data = configuration_data()
conf_data.set_quoted('UNION_VERSION', meson.project_version())
conf_data.set_quoted('UNION_DATADIR', union_datadir)
conf_data.set_quoted('UNION_BINDIR', bindir)
conf_data.set10('HAVE_KWALLET', kwallet_dep.found())
conf_data.set10('HAVE_NETWORKMANAGER', networkmanager_qt_dep.found())
conf_data.set10('HAVE_BALOO', baloo_dep.found())
conf_data.set10('HAVE_KCONFIG', kconfig_dep.found())

config_h = configure_file(
  output : 'config.h',
  configuration : conf_data,
)

# Make config.h available to all subprojects via this include directory
config_inc = include_directories('.')

# =============================================================================
# Subprojects
# =============================================================================
# Each component is built as a separate binary for crash isolation.
# If one component crashes, the session handler can restart it without
# affecting the others. They communicate via D-Bus.

# libunion must be built first - it provides shared utilities used by
# all other components (DesktopFileParser, DBusUtils, ThemeManager)
subdir('libunion')

# Panel: top bar with app menu, indicators, and clock
subdir('panel')

# Launcher: left sidebar with pinned/running app icons (QML-based)
if get_option('enable_launcher')
  subdir('launcher')
endif

# Dash: fullscreen search overlay triggered by Super key (QML-based)
if get_option('enable_dash')
  subdir('dash')
endif

# =============================================================================
# Session Files
# =============================================================================
# Install the .desktop session file so display managers (SDDM, GDM) show
# "Union Desktop" as a login option.

subdir('session')

# =============================================================================
# D-Bus Service Files
# =============================================================================
# Install .service files for D-Bus auto-activation. This allows the D-Bus
# daemon to automatically start Union components when they are called over
# D-Bus (e.g., the Dash is started on-demand when the Super key shortcut
# triggers a D-Bus call to org.union.Dash).

subdir('dbus')

# =============================================================================
# Resource Files
# =============================================================================
# Install shared resources (icons, themes, sounds) to the data directory.
# These are referenced at runtime via the UNION_DATADIR path.

install_subdir(
  'resources/icons',
  install_dir : union_datadir,
)

install_subdir(
  'resources/themes',
  install_dir : union_datadir,
)

install_subdir(
  'resources/sounds',
  install_dir : union_datadir,
)

# =============================================================================
# Build Summary
# =============================================================================
# Print a clear summary of what will be built and which optional features
# are enabled. This helps developers quickly verify their configuration.

summary(
  {
    'Version'           : meson.project_version(),
    'Prefix'            : prefix,
    'Build type'        : get_option('buildtype'),
    'C++ Standard'      : get_option('cpp_std'),
  },
  section : 'Project',
)

summary(
  {
    'Panel'             : true,
    'Launcher'          : get_option('enable_launcher'),
    'Dash'              : get_option('enable_dash'),
  },
  section : 'Components',
  bool_yn : true,
)

summary(
  {
    'KWallet'           : kwallet_dep.found(),
    'KConfig'           : kconfig_dep.found(),
    'NetworkManager'    : networkmanager_qt_dep.found(),
    'Baloo file search' : baloo_dep.found(),
    'SVG support'       : qt6_svg_dep.found(),
  },
  section : 'Optional Features',
  bool_yn : true,
)
