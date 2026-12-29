"""Small project-specific source checks. Run with Python 3.9+."""
import re
from pathlib import Path

root = Path(__file__).resolve().parents[1]
for name in ('PR3', 'PR5'):
    lines = (root / name / 'src/income.h').read_text().splitlines()
    print(name)
    rules = [
        ('temporary date substrings', r'Part\(text\.substr'),
        ('copy source into Income', r', source, ParseNumber'),
        ('missing failbit and error stream checks', r'return in.bad\(\) \|\| !out'),
        ('extra integer scan', r'text.find_first_not_of\("0123456789"'),
    ]
    for label, pattern in rules:
        hits = [(i, len(re.findall(pattern, line)))
                for i, line in enumerate(lines, 1) if re.search(pattern, line)]
        count = sum(n for i, n in hits)
        view = any('Date Parse(std::string_view' in s for s in lines)
        if label.startswith('temporary') and view:
            count, hits = 0, []
        print(label, count, 'lines', [i for i, n in hits])
    docs = ['# ' + name + ' — API', '']
    for i, line in enumerate(lines):
        if line.startswith('///'):
            docs.extend(['## ' + lines[i+1].split('{')[0].strip(), '',
                         line[4:], ''])
    (root / name / 'API.md').write_text('\n'.join(docs), encoding='utf8')
