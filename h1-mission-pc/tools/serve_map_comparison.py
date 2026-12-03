"""Serve the comparison page and its referenced images read-only, on loopback only."""
import argparse
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
import json
from pathlib import Path
from urllib.parse import unquote, urlsplit


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port', type=int, default=8766)
    args = parser.parse_args()
    repo = Path(__file__).resolve().parents[2]
    viewer = repo / 'docs/map-comparison'
    allowed = {p.resolve() for p in viewer.rglob('*') if p.is_file()}
    for data_file in (viewer / 'data').glob('*.js'):
        data = json.loads(data_file.read_text(encoding='utf-8').split('=', 1)[1].rstrip(';\n'))
        urls = [data['atlas']]
        urls.extend(f for key in ('current', 'latest') for f in data[key] if isinstance(f, str))
        urls.extend(f for f in data.get('latestBefore', []) if isinstance(f, str))
        urls.extend(c['url'] for c in data.get('world', {}).get('chunks', []))
        for url in urls:
            path = (viewer / unquote(url)).resolve()
            if not path.is_relative_to(repo) or not path.is_file():
                raise ValueError(f'Invalid viewer image: {url}')
            allowed.add(path)

    class Handler(SimpleHTTPRequestHandler):
        def __init__(self, *a, **kw):
            super().__init__(*a, directory=str(repo), **kw)

        def send_head(self):
            path = Path(self.translate_path(urlsplit(self.path).path)).resolve()
            if path not in allowed:
                self.send_error(404, 'Only comparison files and referenced images are served')
                return None
            return super().send_head()

        def log_message(self, *_):
            pass

    # Windows SO_REUSEADDR can admit overlapping listeners with stale allowlists.
    # Fail clearly rather than silently serving from two preview processes.
    class PreviewServer(ThreadingHTTPServer):
        allow_reuse_address = False

    server = PreviewServer(('127.0.0.1', args.port), Handler)
    print(f'http://127.0.0.1:{args.port}/docs/map-comparison/index.html', flush=True)
    print(f'Read-only allowlist: {len(allowed)} files; loopback only', flush=True)
    server.serve_forever()


if __name__ == '__main__':
    main()
