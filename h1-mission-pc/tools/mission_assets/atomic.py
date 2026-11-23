"""Small atomic records shared by offline packers and model workflows."""
import json
from pathlib import Path
import uuid


def atomic_json(path, value):
    """Commit a JSON record only after its complete UTF-8 document has been written."""
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_name(path.name + '.' + uuid.uuid4().hex + '.tmp')
    temporary.write_text(json.dumps(value, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    temporary.replace(path)
