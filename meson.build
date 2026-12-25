project('singularity-write', 'c',
  version: '0.1.0',
  meson_version: '>= 0.59.0'
)

i18n = import('i18n')
add_project_arguments('-DGETTEXT_PACKAGE="singularity-write"', language: 'c')
subdir('po')

foundation_binary = get_option('foundation_binary')
foundation_widget = get_option('foundation_widget')

if get_option('legacy_vala')
  add_languages('vala', native: false)

  gnome = import('gnome')

  cc            = meson.get_compiler('c')
  gtk_dep       = dependency('sit-1')
  gee_dep       = dependency('gee-0.8')
  webview_dep   = dependency('sit-web-view')
  gtksource_dep = dependency('gtksourceview-5')
  xml_dep       = dependency('libxml-2.0')
  zlib_dep      = dependency('zlib')
  gio_dep       = dependency('gio-2.0')
  gio_unix_dep  = dependency('gio-unix-2.0')
  math_dep      = cc.find_library('m')

  libsingularity_dep = dependency('singularity-1.0',
    fallback: ['libsingularity', 'libsingularity_dep']
  )

  if not meson.is_subproject() and libsingularity_dep.type_name() == 'internal'
    libsingularity_vapi_dir = join_paths(meson.project_build_root(), 'subprojects', 'libsingularity')
    add_project_arguments(['--vapidir=' + libsingularity_vapi_dir], language: 'vala')
  endif

  subdir('legacy/ui')

  resources = gnome.compile_resources(
    'singularity-write-resources',
    'legacy/resources/dev.sinty.write.gresource.xml',
    source_dir: [meson.current_source_dir(), meson.current_build_dir() / 'legacy'],
    dependencies: main_ui
  )

  engine = files(
    'legacy/src/doc/model.vala',
    'legacy/src/doc/styles.vala',
    'legacy/src/doc/fields.vala',
    'legacy/src/doc/stats.vala',
    'legacy/src/io/zip.vala',
    'legacy/src/io/xml.vala',
    'legacy/src/io/docx_reader.vala',
    'legacy/src/io/docx_writer.vala',
    'legacy/src/io/odt_reader.vala',
    'legacy/src/io/odt_writer.vala',
    'legacy/src/io/rtf.vala',
    'legacy/src/io/doc_reader.vala',
    'legacy/src/io/formats.vala',
    'legacy/src/markdown.vala',
    'legacy/src/doc/hyphen.vala',
    'legacy/src/layout/text.vala',
    'legacy/src/layout/engine.vala',
    'legacy/src/layout/render.vala',
    'legacy/src/layout/pdf.vala',
    'legacy/src/doc/edit.vala',
    'legacy/src/doc/review.vala',
    'legacy/src/doc/update.vala',
    'legacy/src/doc/find.vala',
    'legacy/src/doc/merge.vala',
    'legacy/src/doc/proof.vala',
    'legacy/src/io/epub.vala',
    'legacy/src/io/omml.vala',
    'legacy/src/doc/live.vala',
    'legacy/src/doc/script.vala',
  )
  pangocairo_dep = dependency('pangocairo')
  poppler_dep = dependency('poppler-glib')
  json_dep = dependency('json-glib-1.0')
  soup_dep = dependency('libsoup-3.0')
  gst_dep = dependency('gstreamer-1.0')
  engine_deps = [gtk_dep, gee_dep, gio_dep, xml_dep, zlib_dep, math_dep, pangocairo_dep, json_dep, dependency('sqlite3'), libsingularity_dep]
  engine_args = ['--pkg', 'zlib']

  sources = files(
    'legacy/src/main.vala',
    'legacy/src/window.vala',
    'legacy/src/app.vala',
    'legacy/src/agent_intents.vala',
    'legacy/src/collab_bus.vala',
    'legacy/src/cloud_actions.vala',
    'legacy/src/formula_bridge.vala',
    'legacy/src/search_provider.vala',
    'legacy/src/templates.vala',
    'legacy/src/template_gallery.vala',
    'legacy/src/ui/doc_view.vala',
    'legacy/src/ui/print_source.vala',
    'legacy/src/ui/format_bar.vala',
    'legacy/src/ui/ribbon.vala',
    'legacy/src/ui/rich_editor.vala',
    'legacy/src/ui/actions.vala',
    'legacy/src/ui/files.vala',
    'legacy/src/ui/panes.vala',
    'legacy/src/ui/dialogs.vala',
    'legacy/src/ui/live_session.vala',
  )

  executable('singularity-write',
    sources + engine + [resources],
    dependencies: [gtk_dep, gee_dep, webview_dep, gtksource_dep, math_dep, libsingularity_dep, soup_dep, gst_dep, gio_unix_dep] + engine_deps,
    vala_args: engine_args,
    install: true
  )

  shared_module('singularity-write-widget',
    files('legacy/widget/notes_widget.vala'),
    dependencies: [gtk_dep, gee_dep, libsingularity_dep],
    install: true,
    install_dir: get_option('libdir') / 'singularity' / 'widgets'
  )

  templates_test = executable('write-templates-test',
    files('legacy/tests/templates_test.vala', 'legacy/src/templates.vala', 'legacy/src/markdown.vala') + [resources],
    dependencies: [gtk_dep, gee_dep],
  )
  test('templates', templates_test, env: ['TMPDIR=' + meson.current_build_dir()])

  foreach t : ['docx', 'odt', 'formats', 'layout', 'features']
    exe = executable('write-' + t + '-test',
      engine + files('legacy/tests/harness.vala', 'legacy/tests/rich_doc.vala', 'legacy/tests/' + t + '_test.vala'),
      dependencies: engine_deps + [poppler_dep],
      vala_args: engine_args,
    )
    test(t, exe, env: ['WRITE_FIXTURES=' + meson.current_source_dir() / 'write' / 'tests' / 'fixtures', 'TMPDIR=' + meson.current_build_dir()])
  endforeach

  live_names_test = executable('write-live-names-test',
    engine + files('legacy/src/ui/live_session.vala', 'legacy/tests/live_names_test.vala'),
    dependencies: engine_deps + [poppler_dep, libsingularity_dep, soup_dep],
    vala_args: engine_args,
  )
  test('live-names', live_names_test)

  proofing_test = executable('write-proofing-test',
    engine + files('legacy/src/ui/doc_view.vala', 'legacy/tests/harness.vala', 'legacy/tests/proofing_test.vala'),
    dependencies: engine_deps + [poppler_dep, libsingularity_dep],
    vala_args: engine_args,
  )
  test('proofing', proofing_test, env: ['GSETTINGS_BACKEND=memory'])
elif foundation_binary == ''
  foundationc = find_program('foundationc')
  run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'singularity-write', check: true)
  custom_target('singularity-write',
    output: 'singularity-write',
    command: [foundationc, 'build', meson.current_source_dir() / 'singularity-write',
              '--backend', 'llvm', '--native-link', 'sinty-system-core', '-o', '@OUTPUT@'],
    build_always_stale: true,
    build_by_default: true,
    install: true,
    install_dir: get_option('bindir')
  )
else
  install_data(foundation_binary,
    rename: 'singularity-write',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('bindir')
  )
endif

if not get_option('legacy_vala') and foundation_widget == ''
  run_command('foundation', 'package', 'prepare', meson.current_source_dir() / 'widget', check: true)
  widget_bundle = custom_target('widget-bundle',
    output: 'widget-bundle',
    command: [find_program('foundationc'), 'build-library', meson.current_source_dir() / 'widget',
              '--backend', 'llvm', '--kind', 'shared', '-o', '@OUTPUT@'],
    build_always_stale: true
  )
  custom_target('widget-module',
    input: widget_bundle,
    output: 'libsingularity-write-widget.so',
    command: ['cp', '@INPUT@' / 'lib' / 'libsingularity_write_widget.so', '@OUTPUT@'],
    build_by_default: true,
    install: true,
    install_dir: get_option('libdir') / 'singularity' / 'widgets'
  )
elif not get_option('legacy_vala')
  install_data(foundation_widget,
    rename: 'libsingularity-write-widget.so',
    install_mode: 'rwxr-xr-x',
    install_dir: get_option('libdir') / 'singularity' / 'widgets'
  )
endif

install_data('widget/dev.sinty.write.notes.widget',
  install_dir: get_option('datadir') / 'singularity' / 'widgets'
)

install_data('data/dev.sinty.write.search-provider.ini',
  rename: 'dev.sinty.write.ini',
  install_dir: get_option('datadir') / 'singularity' / 'search-providers'
)
configure_file(
  input: 'data/dev.sinty.write.service.in',
  output: 'dev.sinty.write.service',
  configuration: {'bindir': get_option('prefix') / get_option('bindir')},
  install_dir: get_option('datadir') / 'dbus-1' / 'services'
)

install_data('data/dev.sinty.write.desktop',
  install_dir: get_option('datadir') / 'applications'
)
install_data('data/dev.sinty.write.gschema.xml',
  install_dir: get_option('datadir') / 'glib-2.0' / 'schemas'
)
install_data('data/dev.sinty.write.json',
  install_dir: get_option('datadir') / 'singularity' / 'app-settings'
)
if not get_option('legacy_vala')
  install_subdir('data/icons/scalable',
    install_dir: get_option('datadir') / 'singularity-write' / 'icons' / 'hicolor'
  )
endif
install_data('data/icons/dev.sinty.write.svg',
  install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
)

iride = find_program('iride', required: get_option('iride'))
if iride.found()
  custom_target('iride-icon',
    input: 'data/icons/iride/iride.json',
    output: 'dev.sinty.write.iride',
    depend_files: files(
      'data/icons/iride/layers/000.svg',
      'data/icons/iride/layers/001.svg',
      'data/icons/iride/layers/002.svg',
      'data/icons/iride/layers/003.svg',
      'data/icons/iride/layers/004.svg',
      'data/icons/iride/layers/005.svg',
      'data/icons/iride/layers/006.svg',
      'data/icons/iride/layers/007.svg',
      'data/icons/iride/layers/008.svg',
      'data/icons/iride/layers/009.svg',
      'data/icons/iride/layers/010.svg',
    ),
    command: [iride, 'build', meson.current_source_dir() / 'data' / 'icons' / 'iride', '@OUTPUT@'],
    install: true,
    install_dir: get_option('datadir') / 'icons' / 'hicolor' / 'scalable' / 'apps'
  )
endif

install_data('data/capabilities/dev.sinty.Collab.Document1.ini',
  install_dir: get_option('datadir') / 'singularity' / 'capabilities')

install_subdir('guide/C',
  install_dir: get_option('datadir') / 'singularity' / 'help'
)
