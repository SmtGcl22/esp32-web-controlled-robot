import re

with open('index_html.h', 'r', encoding='utf-8') as f:
    content = f.read()

m = re.search(r'R"rawliteral\((.*?)\)rawliteral"', content, re.DOTALL)
if m:
    with open('preview.html', 'w', encoding='utf-8') as f:
        f.write(m.group(1))
    print("preview.html created")
else:
    print("no match")
