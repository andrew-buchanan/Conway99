"""Verify the public supplement bytes; does not extract or run its contents."""
from pathlib import Path, PurePosixPath
import hashlib, json, sys, zipfile

def verify():
    root = Path(__file__).resolve().parent
    manifest = json.loads((root/'supplement_manifest.json').read_bytes())
    expected = manifest['members']
    names = [m['archive_path'] for m in expected]
    if len(names) != len(set(names)):
        raise ValueError('duplicate manifest member')
    archive = root/'supplement.zip'
    if hashlib.sha256(archive.read_bytes()).hexdigest() != manifest['archive_sha256']:
        raise ValueError('archive digest mismatch')
    with zipfile.ZipFile(archive) as z:
        if len(z.namelist()) != len(set(z.namelist())) or set(z.namelist()) != set(names):
            raise ValueError('member-set mismatch')
        for m in expected:
            name = m['archive_path']
            p = PurePosixPath(name)
            if p.is_absolute() or '..' in p.parts or '\\' in name or ':' in name:
                raise ValueError('unsafe archive path')
            data = z.read(name)
            if len(data) != m['bytes'] or hashlib.sha256(data).hexdigest() != m['sha256']:
                raise ValueError('bad bytes: '+name)
    for item in manifest['companion_files']:
        data = (root/item['name']).read_bytes()
        if len(data) != item['bytes'] or hashlib.sha256(data).hexdigest() != item['sha256']:
            raise ValueError('companion digest mismatch: '+item['name'])
    print('PASS: exact archive members, hashes and companion files; no mathematical execution')

if __name__ == '__main__':
    if sys.argv[1:] not in ([], ['verify']):
        raise SystemExit('Usage: python supplement_build.py verify')
    verify()
