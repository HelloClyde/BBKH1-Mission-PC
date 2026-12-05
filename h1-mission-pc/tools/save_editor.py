"""Launch the standalone desktop editor without loading the game or AI models."""
if __name__ == '__main__':
    try:
        from save_editor.app import main
        main()
    except Exception:
        # Windowed executables have no stderr console; keep startup diagnostics available.
        from pathlib import Path
        import tempfile
        import traceback
        import sys
        import json
        error = traceback.format_exc()
        Path(tempfile.gettempdir(), 'H1-Mission-Save-Editor-error.log').write_text(
            error, encoding='utf-8')
        if '--self-test-report' in sys.argv:
            index = sys.argv.index('--self-test-report')
            Path(sys.argv[index + 1]).write_text(json.dumps({'complete': False, 'error': error}), encoding='utf-8')
            raise SystemExit(1)
        raise
