// Mock only the service boundary. Exercise the bundled page and native wire format.
(() => {
  const get = id => document.getElementById(id);
  const wait = ms => new Promise(resolve => setTimeout(resolve, ms));
  const response = data => new Response(JSON.stringify(data));
  let saves = 0, mask = 31, reject = false;
  window.fetch = async (path, options) => {
    if (path.endsWith('/browser')) return response({
      authenticated: true, settingsWire: true, scheduling: true, preview: true,
      cities: {london: {name: 'London, United Kingdom', timezone: 'Europe/London'}}
    });
    if (path.endsWith('/config') && options?.method === 'PUT') {
      const [revision, , bits] = options.headers['X-Adhan-Settings'].split('|');
      await wait(45);
      if (reject || Number(revision) !== saves + 1)
        return new Response('{"error":"Request failed. Try again."}', {status: 409});
      mask = Number(bits);
      saves++;
    }
    const names = ['fajr', 'dhuhr', 'asr', 'maghrib', 'isha'];
    return response({
      revision: 1 + saves, timezone: 'Europe/London', mode: 'automatic',
      calculation: {city: 'london', method: 'mwl', asr: 1, high_latitude: 'angle'},
      next: 'asr \u00b7 Wed 23 Dec at 14:32', nextSeconds: 5040,
      prayers: Object.fromEntries(names.map((id, i) => [id, {enabled: Boolean(mask & (1 << i)), time: ''}])),
      today: Object.fromEntries(names.map(id => [id, '05:55']))
    });
  };

  setTimeout(async () => {
    const errors = [];
    function check(ok, name) { if (!ok) errors.push(name); }
    const a = get('fajr-enabled'), b = get('isha-enabled');
    const summary = () => get('settings').dataset.view === 'summary';
    check(document.documentElement.dir === 'rtl' && summary(), 'initial dashboard');
    const theme = get('theme');
    const visible = icon => getComputedStyle(theme.querySelector(icon)).display !== 'none';
    check(visible('.sun') && !visible('.moon') && theme.getAttribute('aria-label') === 'استخدام المظهر الفاتح', 'Arabic sun');
    get('language').value = 'en';
    get('language').dispatchEvent(new Event('change'));
    check(document.documentElement.dir === 'ltr' && get('countdown').textContent === 'In 1 hr 24 min', 'language');
    check(theme.getAttribute('aria-label') === 'Use light theme', 'English sun');
    theme.click();
    check(!visible('.sun') && visible('.moon') && theme.getAttribute('aria-label') === 'Use dark theme', 'English moon');
    theme.click();
    check(visible('.sun') && !visible('.moon'), 'restore sun');
    theme.click();
    check(document.documentElement.dataset.theme === 'light', 'theme');
    a.focus();
    a.click();
    await wait(130);
    check(mask === 30 && summary() && document.activeElement === a, 'focus');
    a.click();
    b.click();
    await wait(210);
    check(saves === 3 && mask === 15 && summary(), 'rapid changes');
    reject = true;
    b.click();
    await wait(110);
    check(!b.checked && summary() && get('feedback').textContent, 'rollback');
    get('change-settings').click();
    b.click();
    check(history.state?.adhanEdit, 'history');
    history.back();
    await wait(300);
    check(summary() && !b.checked && saves === 3, 'back');
    get('dash-location').click();
    check(!get('city-overlay').hidden, 'city picker');
    get('close-picker').click();
    check(summary() && get('city-overlay').hidden, 'cancel');
    document.body.dataset.check = errors.join(',') || 'passed';
  }, 250);
})();
