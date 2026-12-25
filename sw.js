// Nejdřív síť (ať se aplikace sama aktualizuje), bez internetu uložená kopie.
const C = 'tabule', F = ['./', 'app.webmanifest', 'icon-192.png', 'icon-512.png'];
addEventListener('install', e => e.waitUntil(caches.open(C).then(c => c.addAll(F)).then(() => skipWaiting())));
addEventListener('activate', e => e.waitUntil(clients.claim()));
addEventListener('fetch', e => {
  const u = new URL(e.request.url);
  if (e.request.method !== 'GET' || u.origin !== location.origin || /\.(exe|apk)$/.test(u.pathname)) return;
  e.respondWith((async () => {
    const c = await caches.open(C), key = e.request.mode === 'navigate' ? './' : e.request;
    try {
      const r = await fetch(e.request, { signal: AbortSignal.timeout(4000) });
      if (r.ok) await c.put(key, r.clone());
      return r;
    } catch (x) { return (await c.match(key)) || Response.error(); }
  })());
});
