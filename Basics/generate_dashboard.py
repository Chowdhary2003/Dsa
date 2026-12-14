#!/usr/bin/env python3
"""Regenerate the searchable problem overview from Markdown front matter.

Run from the extracted Basics folder:
    python generate_dashboard.py
"""
from __future__ import annotations

import html
import json
import re
from pathlib import Path
from urllib.parse import quote

ROOT = Path(__file__).resolve().parent
EXCLUDED = {"INDEX.md", "README.md"}


def read_front_matter(text: str) -> dict[str, str]:
    match = re.match(r"\A---\s*\n(.*?)\n---", text, re.S)
    metadata: dict[str, str] = {}
    if not match:
        return metadata
    for line in match.group(1).splitlines():
        if ":" in line:
            key, value = line.split(":", 1)
            metadata[key.strip()] = value.strip().strip('"\'')
    return metadata


def first_problem_paragraph(text: str) -> str:
    match = re.search(r"^##\s+Problem\s*$([\s\S]*?)(?=^##\s|\Z)", text, re.M)
    if not match:
        return ""
    paragraphs = [p.strip() for p in re.split(r"\n\s*\n", match.group(1).strip()) if p.strip()]
    if not paragraphs:
        return ""
    value = re.sub(r"`([^`]*)`", r"\1", paragraphs[0])
    value = re.sub(r"\[([^\]]+)\]\([^)]+\)", r"\1", value)
    value = re.sub(r"[*_#>]", "", value)
    value = re.sub(r"\s+", " ", value).strip()
    return value[:180] + ("…" if len(value) > 180 else "")


def load_problems() -> list[dict[str, str]]:
    problems = []
    for path in ROOT.rglob("*.md"):
        if path.name in EXCLUDED or path.name.startswith("."):
            continue
        text = path.read_text(encoding="utf-8")
        meta = read_front_matter(text)
        title_match = re.search(r"^#\s+(.+)$", text, re.M)
        title = title_match.group(1).strip() if title_match else path.stem.replace("-", " ").title()
        rel = path.relative_to(ROOT).as_posix()
        folder_prefix = path.parent.name.split("-", 1)[0]
        problems.append({
            "title": title,
            "topic": meta.get("topic", path.parent.name.replace("-", " ").title()),
            "pattern": meta.get("pattern", "—"),
            "difficulty": meta.get("difficulty", "unknown").title(),
            "language": meta.get("language", ""),
            "description": first_problem_paragraph(text),
            "path": rel,
            "href": "/".join(quote(part) for part in rel.split("/")),
            "topic_order": folder_prefix if folder_prefix.isdigit() else "99",
        })
    return sorted(problems, key=lambda p: (p["topic_order"], p["topic"].casefold(), p["title"].casefold()))


def write_dashboard(problems: list[dict[str, str]]) -> None:
    payload = json.dumps(problems, ensure_ascii=False).replace("</", "<\\/")
    page = r"""
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Problem Library · At a glance</title>
<style>
:root { color-scheme: light; --ink:#17212b; --muted:#647180; --line:#e4e9ee; --panel:#fff; --canvas:#f5f7f9; --accent:#225c85; --soft:#eaf2f8; }
* { box-sizing:border-box; }
body { margin:0; background:var(--canvas); color:var(--ink); font:14px/1.45 Inter,ui-sans-serif,system-ui,-apple-system,"Segoe UI",sans-serif; }
main { width:min(1440px, calc(100% - 40px)); margin:32px auto 60px; }
header { display:flex; justify-content:space-between; align-items:flex-end; gap:20px; margin-bottom:22px; }
.eyebrow { color:var(--accent); text-transform:uppercase; letter-spacing:.12em; font-size:11px; font-weight:750; }
h1 { margin:4px 0 4px; font-size:clamp(25px,3vw,34px); letter-spacing:-.04em; }
.sub { margin:0; color:var(--muted); }
.header-note { color:var(--muted); font-size:12px; text-align:right; }
.stats { display:grid; grid-template-columns:repeat(auto-fit,minmax(145px,1fr)); gap:10px; margin:20px 0 18px; }
.stat { background:var(--panel); border:1px solid var(--line); border-radius:10px; padding:13px 15px; }
.stat strong { display:block; font-size:23px; line-height:1.1; letter-spacing:-.03em; }
.stat span { color:var(--muted); font-size:12px; }
.panel { background:var(--panel); border:1px solid var(--line); border-radius:12px; overflow:hidden; }
.toolbar { padding:15px; border-bottom:1px solid var(--line); }
.controls { display:grid; grid-template-columns:minmax(220px,1fr) 190px auto; gap:10px; align-items:center; }
input[type=search], select { width:100%; height:39px; border:1px solid #d8e0e7; border-radius:8px; background:white; padding:0 12px; font:inherit; color:var(--ink); outline:none; }
input[type=search]:focus, select:focus { border-color:var(--accent); box-shadow:0 0 0 3px #225c8518; }
.toggle { color:var(--muted); white-space:nowrap; font-size:12px; display:flex; gap:7px; align-items:center; }
.topics { display:flex; flex-wrap:wrap; gap:7px; margin-top:12px; }
.topic-btn { border:1px solid var(--line); border-radius:999px; background:#fff; color:#40505e; padding:6px 10px; font:inherit; font-size:12px; cursor:pointer; }
.topic-btn:hover { border-color:#aabaca; }
.topic-btn.active { background:var(--soft); color:var(--accent); border-color:#b9d0e0; font-weight:700; }
.topic-btn span { opacity:.7; margin-left:4px; font-variant-numeric:tabular-nums; }
.resultbar { display:flex; justify-content:space-between; gap:12px; padding:11px 15px; color:var(--muted); font-size:12px; border-bottom:1px solid var(--line); }
.table-wrap { overflow:auto; }
table { width:100%; border-collapse:collapse; min-width:700px; }
thead th { position:sticky; top:0; z-index:1; background:#f8fafb; color:#5d6b78; text-align:left; text-transform:uppercase; letter-spacing:.07em; font-size:10px; font-weight:750; padding:10px 13px; border-bottom:1px solid var(--line); }
tbody td { padding:10px 13px; border-bottom:1px solid #edf0f3; vertical-align:top; }
tbody tr:last-child td { border-bottom:0; }
tbody tr:hover { background:#f9fbfc; }
.num { color:#9aa5af; width:42px; font-size:11px; font-variant-numeric:tabular-nums; }
.problem a { color:var(--ink); text-decoration:none; font-weight:650; }
.problem a:hover { color:var(--accent); text-decoration:underline; }
.desc { display:none; color:var(--muted); font-size:11px; line-height:1.4; margin-top:3px; max-width:780px; }
body.show-desc .desc { display:block; }
.topic-tag { display:inline-block; border-radius:5px; background:#f0f3f6; color:#495866; padding:3px 7px; font-size:11px; white-space:nowrap; }
.pattern { color:#536271; font-size:12px; }
.level { color:#61704e; background:#f1f5eb; border-radius:5px; padding:3px 7px; font-size:10px; white-space:nowrap; }
.empty { padding:42px 15px; text-align:center; color:var(--muted); }
footer { color:var(--muted); font-size:11px; margin-top:12px; }
@media (max-width:700px) {
 main { width:calc(100% - 20px); margin:18px auto 40px; }
 header { align-items:flex-start; flex-direction:column; }
 .header-note { text-align:left; }
 .controls { grid-template-columns:1fr 1fr; }
 input[type=search] { grid-column:1/-1; }
 .toggle { grid-column:1/-1; }
 .stats { grid-template-columns:repeat(2,minmax(0,1fr)); }
}
</style>
</head>
<body>
<main>
<header>
  <div>
    <div class="eyebrow">Problem library</div>
    <h1>All problems, at a glance</h1>
    <p class="sub">One searchable view across every topic, pattern, and difficulty.</p>
  </div>
  <div class="header-note">Select any problem title to open its Markdown note.<br>New notes are picked up when you regenerate this dashboard.</div>
</header>
<section class="stats" id="stats" aria-label="Library summary"></section>
<section class="panel">
  <div class="toolbar">
    <div class="controls">
      <input id="search" type="search" placeholder="Search problems, topics, or patterns…" aria-label="Search problems">
      <select id="sort" aria-label="Sort problems">
        <option value="topic">Sort: Topic</option>
        <option value="title">Sort: Problem name</option>
        <option value="pattern">Sort: Pattern</option>
        <option value="difficulty">Sort: Difficulty</option>
      </select>
      <label class="toggle"><input id="showDesc" type="checkbox"> Show problem summaries</label>
    </div>
    <div class="topics" id="topics" aria-label="Filter by topic"></div>
  </div>
  <div class="resultbar"><span id="resultCount" aria-live="polite"></span><span id="sortHint">All topics · topic order</span></div>
  <div class="table-wrap">
    <table>
      <thead><tr><th>#</th><th>Problem</th><th>Topic</th><th>Pattern</th><th>Level</th></tr></thead>
      <tbody id="rows"></tbody>
    </table>
    <div class="empty" id="empty" hidden>No matching problems. Try a different search or topic.</div>
  </div>
</section>
<footer>Overview generated from the metadata in each problem note. Run <code>python generate_dashboard.py</code> after adding or editing notes.</footer>
</main>
<script>
const problems = __PROBLEMS__;
const topicOrder = [...new Set(problems.map(p => p.topic))];
let activeTopic = "All topics";
const $ = id => document.getElementById(id);
const esc = value => String(value ?? "").replace(/[&<>"']/g, ch => ({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[ch]));
function stats() {
  const topics = new Set(problems.map(p => p.topic)).size;
  const patterns = new Set(problems.flatMap(p => p.pattern.split("·").map(x => x.trim()).filter(Boolean))).size;
  const beginner = problems.filter(p => p.difficulty.toLowerCase() === "beginner").length;
  const entries = [[problems.length, "Problems"], [topics, "Topics"], [patterns, "Distinct pattern labels"], [beginner, "Beginner problems"]];
  $("stats").innerHTML = entries.map(([n,label]) => `<div class="stat"><strong>${n}</strong><span>${label}</span></div>`).join("");
}
function topicButtons() {
  const counts = Object.fromEntries(topicOrder.map(t => [t, problems.filter(p => p.topic === t).length]));
  const buttons = [["All topics", problems.length], ...topicOrder.map(t => [t, counts[t]])];
  $("topics").innerHTML = buttons.map(([t,n]) => `<button class="topic-btn ${activeTopic===t?"active":""}" data-topic="${esc(t)}">${esc(t)}<span>${n}</span></button>`).join("");
  $("topics").querySelectorAll("button").forEach(btn => btn.addEventListener("click", () => {
    activeTopic = btn.dataset.topic; topicButtons(); render();
  }));
}
function filtered() {
  const query = $("search").value.trim().toLowerCase();
  const sort = $("sort").value;
  const result = problems.filter(p => {
    const inTopic = activeTopic === "All topics" || p.topic === activeTopic;
    const haystack = [p.title,p.topic,p.pattern,p.difficulty,p.description].join(" ").toLowerCase();
    return inTopic && (!query || haystack.includes(query));
  });
  result.sort((a,b) => {
    if (sort === "title") return a.title.localeCompare(b.title);
    if (sort === "pattern") return a.pattern.localeCompare(b.pattern) || a.title.localeCompare(b.title);
    if (sort === "difficulty") return a.difficulty.localeCompare(b.difficulty) || a.title.localeCompare(b.title);
    return topicOrder.indexOf(a.topic)-topicOrder.indexOf(b.topic) || a.title.localeCompare(b.title);
  });
  return result;
}
function render() {
  const result = filtered();
  $("resultCount").textContent = `Showing ${result.length} of ${problems.length} problems`;
  $("sortHint").textContent = `${activeTopic} · ${$("sort").selectedOptions[0].text.replace("Sort: ","").toLowerCase()} order`;
  $("rows").innerHTML = result.map((p,i) => `<tr>
    <td class="num">${String(i+1).padStart(2,"0")}</td>
    <td class="problem"><a href="${esc(p.href)}">${esc(p.title)}</a><div class="desc">${esc(p.description)}</div></td>
    <td><span class="topic-tag">${esc(p.topic)}</span></td>
    <td class="pattern">${esc(p.pattern)}</td>
    <td><span class="level">${esc(p.difficulty)}</span></td>
  </tr>`).join("");
  $("empty").hidden = result.length !== 0;
}
$("search").addEventListener("input", render);
$("sort").addEventListener("change", render);
$("showDesc").addEventListener("change", e => document.body.classList.toggle("show-desc", e.target.checked));
document.addEventListener("keydown", e => {
  if (e.key === "/" && !["INPUT","TEXTAREA","SELECT"].includes(document.activeElement.tagName)) {
    e.preventDefault(); $("search").focus();
  }
  if (e.key === "Escape" && document.activeElement === $("search")) {
    $("search").value = ""; render(); $("search").blur();
  }
});
stats(); topicButtons(); render();
</script>
</body>
</html>
"""
    page = page.replace("__PROBLEMS__", payload)
    (ROOT / "dashboard.html").write_text(page, encoding="utf-8")


def write_index(problems: list[dict[str, str]]) -> None:
    topics: dict[str, list[dict[str, str]]] = {}
    for p in problems:
        topics.setdefault(p["topic"], []).append(p)
    lines = [
        "# Problem index",
        "",
        "> For the interactive, searchable overview, open [dashboard.html](dashboard.html).",
        "> Run `python generate_dashboard.py` after adding or editing problem notes.",
        "",
        "## Topic overview",
        "",
        "| Topic | Problems |",
        "|---|---:|",
    ]
    for topic, items in topics.items():
        lines.append(f"| {topic} | {len(items)} |")
    lines += [
        "",
        f"**Total: {len(problems)} problems across {len(topics)} topics.**",
        "",
        "## Complete problem list",
        "",
        "| Topic | Problem | Pattern | Level |",
        "|---|---|---|---|",
    ]
    for p in problems:
        title = p["title"].replace("|", r"\|")
        topic = p["topic"].replace("|", r"\|")
        pattern = p["pattern"].replace("|", r"\|")
        lines.append(f"| {topic} | [{title}]({p['href']}) | {pattern} | {p['difficulty']} |")
    (ROOT / "INDEX.md").write_text("\n".join(lines) + "\n", encoding="utf-8")


if __name__ == "__main__":
    items = load_problems()
    write_dashboard(items)
    write_index(items)
    print(f"Updated dashboard.html and INDEX.md with {len(items)} problems.")
