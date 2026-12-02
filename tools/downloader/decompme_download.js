// Downloads decomp.me's matched scratches for one PlayStation platform, in Safari.
//
// How to use (one platform at a time, in one tab):
//   1. Open https://decomp.me in Safari and open the console (Option-Command-C).
//   2. Paste the block below (everything from "window.dm" to the end) and press Return. Nothing starts yet.
//   3. Type ONE of these lines and press Return:
//        dm("ps2")     PlayStation 2 (continues where the last download stopped, part 38)
//        dm("ps1")     PlayStation 1
//        dm("psp")     PlayStation Portable
//        dm("ps3")     PlayStation 3 (says "nothing to download" if decomp.me has no PS3 scratches)
//   4. Leave the tab open. Files land in Downloads as decompme-<platform>-part-NNN.json (500 scratches each) and
//      decompme-<platform>-complete.json at the end. If Safari asks whether decomp.me may download several files,
//      click Allow.
//   If it stops (tab closed, Mac asleep): reload decomp.me, paste the block again and type the same line. It
//   remembers what it saved and carries on from there.

window.dm = async (platform) => {
  const PART = 500;                                            // scratches per saved file
  const sleep = ms => new Promise(r => setTimeout(r, ms));
  const getJSON = async url => {                               // patient: waits whenever the site is busy
    for (let t = 0; ; t++) {
      const r = await fetch(url);
      if (r.ok) return r.json();
      if (r.status === 404) throw new Error("gone");
      const wait = Number(r.headers.get("Retry-After")) * 1000 || Math.min(120000, 3000 * 2 ** Math.min(t, 6));
      console.log(`${platform}: site busy (${r.status}), waiting ${Math.round(wait / 1000)}s`);
      await sleep(wait);
    }
  };
  const save = (name, data) => Object.assign(document.createElement("a"), {
    href: URL.createObjectURL(new Blob([JSON.stringify(data)], { type: "application/json" })), download: name }).click();
  const load = (k, d) => { try { return JSON.parse(localStorage.getItem(k)) ?? d; } catch { return d; } };
  const keep = (k, v) => { try { localStorage.setItem(k, JSON.stringify(v)); } catch (e) { console.warn("couldn't remember progress", e); } };

  if (load(`dm-${platform}-complete`, false)) return console.log(`${platform}: already complete`);
  // 1. the list of matched scratches (remembered, so a rerun skips this)
  let slugs = load(`dm-${platform}-list`, null);
  if (!slugs) {
    slugs = [];
    let url = `/api/scratch?platform=${platform}&page_size=100`, n = 0;
    while (url) {
      const page = await getJSON(url);
      n += page.results.length;
      slugs.push(...page.results.filter(s => s.score === 0 || s.match_override || s.score === undefined).map(s => s.slug));
      url = page.next;
      if (n % 2000 === 0) console.log(`${platform}: listed ${n}, matched ${slugs.length}`);
      await sleep(300);
    }
    if (!slugs.length) return console.log(`${platform}: nothing to download (decomp.me has no matched scratches for it)`);
    keep(`dm-${platform}-list`, slugs);
  }
  // 2. download what isn't saved yet, saving a part file every 500
  const done = new Set(load(`dm-${platform}-done`, []));
  let part = load(`dm-${platform}-part`, 0);
  const todo = slugs.filter(s => !done.has(s));
  console.log(`${platform}: ${slugs.length} matched, ${done.size} already saved, ${todo.length} to go`);
  let buffer = [], next = 0;
  const flush = () => {
    if (!buffer.length) return;
    part += 1;
    save(`decompme-${platform}-part-${String(part).padStart(3, "0")}.json`, buffer);
    buffer.forEach(s => done.add(s.slug));
    keep(`dm-${platform}-done`, [...done]);
    keep(`dm-${platform}-part`, part);
    console.log(`${platform}: saved part ${part} (${done.size} of ${slugs.length} saved)`);
    buffer = [];
  };
  const worker = async () => {
    while (next < todo.length) {
      const slug = todo[next++];
      try {
        const d = await getJSON(`/api/scratch/${slug}`);
        if (d.score === 0 || d.match_override)
          buffer.push({ platform, slug: d.slug, name: d.name, compiler: d.compiler, flags: d.compiler_flags,
                        score: d.score, max_score: d.max_score, match_override: d.match_override,
                        source: d.source_code, context: d.context });
        else buffer.push({ platform, slug, skip: true });   // not a match after all: remembered, not used
      } catch (e) { done.add(slug); }                       // deleted scratch: don't try again
      if (buffer.length >= PART) flush();
      await sleep(150);
    }
  };
  await Promise.all(Array.from({ length: 4 }, worker));
  flush();
  save(`decompme-${platform}-complete.json`, { platform, saved: done.size, matched: slugs.length });
  keep(`dm-${platform}-complete`, true);
  console.log(`${platform}: complete`);
};
console.log('ready: type dm("ps2"), dm("ps1"), dm("psp") or dm("ps3")');
