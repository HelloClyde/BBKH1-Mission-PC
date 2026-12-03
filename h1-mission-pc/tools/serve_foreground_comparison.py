"""Serve only the generated foreground comparison and its declared images on loopback."""
import argparse
from http.server import SimpleHTTPRequestHandler,ThreadingHTTPServer
import json
from pathlib import Path
from urllib.parse import unquote,urlsplit


def main():
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('--port',type=int,default=8767)
    parser.add_argument('--gallery',default='docs/foreground-comparison',help='Comparison directory inside the repository')
    parser.add_argument('--allow-pending-images',action='store_true',help='Whitelist declared, confined PNG outputs that are still being generated')
    args=parser.parse_args();repo=Path(__file__).resolve().parents[2];viewer=(repo/args.gallery).resolve()
    if not viewer.is_relative_to(repo):raise ValueError('Comparison directory is outside repository')
    data=json.loads((viewer/'viewer.json').read_text());allowed={viewer/'index.html',viewer/'viewer.json'}
    for url in data['allowedImages']:
        path=(viewer/unquote(url)).resolve()
        pending=args.allow_pending_images and path.suffix.lower()=='.png' and path.parent.is_dir()
        if not path.is_relative_to(repo) or (not path.is_file() and not pending):raise ValueError('Invalid foreground image')
        allowed.add(path)
    class Handler(SimpleHTTPRequestHandler):
        def __init__(self,*a,**kw):super().__init__(*a,directory=str(repo),**kw)
        def send_head(self):
            path=Path(self.translate_path(urlsplit(self.path).path)).resolve()
            if path not in allowed:self.send_error(404);return None
            return super().send_head()
        def log_message(self,*_):pass
    class Server(ThreadingHTTPServer):allow_reuse_address=False
    print(f'http://127.0.0.1:{args.port}/{viewer.relative_to(repo).as_posix()}/index.html',flush=True)
    Server(('127.0.0.1',args.port),Handler).serve_forever()


if __name__=='__main__':main()
