# =============================================================================
# Union Session - Display Manager and Session Setup
# =============================================================================
#
# Installs the files needed for Union Desktop to appear as a login
# option in display managers (SDDM, GDM, LightDM):
#
#   - union.desktop  : XSession entry shown on the login screen
#                      Installed to /usr/share/xsessions/ (the standard
#                      directory for X11 session entries per FHS)
#
#   - union-session  : Startup script that launches all components
#                      Installed to bindir (/usr/bin/) with execute permission
#
# The session script:
#   1. Sets XDG environment variables (DESKTOP_SESSION, XDG_CURRENT_DESKTOP)
#   2. Starts KDE integration services (KWallet, Polkit agent, Baloo)
#   3. Starts KWin as the window manager (shared with Plasma)
#   4. Launches union-panel and union-launcher
#   5. Monitors component health and restarts on crash
#   6. Cleans up when KWin exits (logout/shutdown)
#
# Note: D-Bus service files (.service) are installed separately from the
# dbus/ subdirectory. They enable auto-activation of Union components.
# =============================================================================

if get_option('install_session')

  # Install the .desktop file to xsessions directory so display managers
  # list "Union Desktop" as a login option.
  install_data(
    'union.desktop',
    install_dir : sessions_dir,
  )

  # Install the session startup script to bindir.
  # Mark as executable (install_mode includes the execute bit).
  install_data(
    'union-session',
    install_dir : bindir,
    install_mode : 'rwxr-xr-x',
  )

endif
