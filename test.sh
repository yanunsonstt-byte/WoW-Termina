set -eu
gcc -O2 -fshort-wchar test.c -o unit
./unit > fixtures.jsonl
python3 - <<'PY'
import json
a,b=map(json.loads,open('fixtures.jsonl'))
assert a['model']=='model-test' and a['stream'] and not a['store'] and len(a['input'])==9
assert all(m['tools'][0]['type']=='web_search' and m['tool_choice']=='required' for m in (a,b))
assert 'English' in b['instructions'] and 'brasileiro' in a['instructions']
t,i=b['input'][-1]['content']
assert 'Couraria' in t['text'] and i['image_url']=='data:image/png;base64,YWJj'
print('SSE, multimodal, web, context and permissions OK')
PY
gcc -O2 -fshort-wchar sessiontest.c -o s-test
./s-test
echo "Simulated session/refresh/logout OK"
if command -v lua5.4 >/dev/null; then lua5.4 teste.lua; else texlua teste.lua; fi
gcc -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections -fshort-wchar uitest.c -o ui-test
./ui-test
echo "Layout and language switching (mock Win32) OK"
gcc -O2 -fshort-wchar journaltest.c -l:libsqlite3.so.0 -o journal-test
./journal-test
echo 'SQLite reopen, character isolation, temporary mode, deletion, level and reactions OK'
