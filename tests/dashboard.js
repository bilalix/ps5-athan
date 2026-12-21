// Mock only the service boundary. Exercise the bundled page and native wire format.
(() => {
  const get = id => document.getElementById(id);
  const wait = ms => new Promise(resolve => setTimeout(resolve, ms));
  const response = data => new Response(JSON.stringify(data));
  let saves = 0, mask = 31, reject = false;
  window.fetch = async (path, options) => {
    if (path.endsWith('/browser')) return response({
      authenticated: true, settingsWire: true, scheduling: true, preview: true,
      cities: window.fixtureCities
    });
    if (path.endsWith('/config') && options?.method === 'PUT') {
      const [revision, , bits] = options.headers['X-Adhan-Settings'].split('|');
      if (options.headers['X-Adhan-Settings'].split('|')[8] !== 'london') throw new Error('lost saved city');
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
    async function checkAbout(arabic) {
      const page = get('about'), trigger = get('open-about');
      trigger.click();
      const label = arabic ? 'حول التطبيق والتراخيص' : 'About & Licences';
      check(!page.hidden && document.querySelector('main').hidden && get('about-title').textContent === label &&
        trigger.textContent === label && document.activeElement === get('close-about'), 'open ' + label);
      check(page.innerText.includes('0.9.0-beta') && page.innerText.includes('THIRD_PARTY_NOTICES.md') &&
        page.innerText.includes(arabic ? 'دون ضمان' : 'without warranty') &&
        !page.innerText.includes(arabic ? 'without warranty' : 'دون ضمان'), 'notice ' + label);
      check(document.documentElement.scrollWidth <= innerWidth, 'width ' + label);
      if (arabic) get('close-about').click();
      else document.dispatchEvent(new KeyboardEvent('keydown', {key:'BrowserBack', cancelable:true}));
      await wait(150);
      check(page.hidden && !document.querySelector('main').hidden && document.activeElement === trigger, 'close ' + label);
    }
    await checkAbout(true);
    const pin = get('dash-location').querySelector('svg');
    function checkPin() {
      const box = pin.getBoundingClientRect();
      const label = get('dash-city').getBoundingClientRect();
      check(pin.getAttribute('aria-hidden') === 'true' && pin.getAttribute('focusable') === 'false'
        && box.width > 0 && box.height > 0 && label.width > 0
        && (document.documentElement.dir === 'rtl' ? box.left >= label.right : box.right <= label.left)
        && getComputedStyle(pin).fill === getComputedStyle(get('dash-location')).color,
        'location pin ' + document.documentElement.lang);
    }
    checkPin();
    const theme = get('theme');
    const visible = icon => getComputedStyle(theme.querySelector(icon)).display !== 'none';
    check(visible('.sun') && !visible('.moon') && theme.getAttribute('aria-label') === 'استخدام المظهر الفاتح', 'Arabic sun');
    get('language').value = 'en';
    get('language').dispatchEvent(new Event('change'));
    check(document.documentElement.dir === 'ltr' && get('countdown').textContent === 'In 1 hr 24 min', 'language');
    check(theme.getAttribute('aria-label') === 'Use light theme', 'English sun');
    theme.click();
    checkPin();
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
    await checkAbout(false);
    check(get('settings').dataset.view === 'edit' && saves === 3, 'about kept edit');
    b.click();
    check(history.state?.adhanEdit, 'history');
    history.back();
    await wait(300);
    check(summary() && !b.checked && saves === 3, 'back');
    get('dash-location').click();
    check(!get('city-overlay').hidden, 'city picker');
    const search = get('edit-city-search');
    for (const [query, expected] of [['Cairo', 'Cairo, Egypt'], ['Dubai', 'Dubai, United Arab Emirates'],
                                     ['London', 'London, United Kingdom'], ['برمنغهام', 'Birmingham, United Kingdom']]) {
      search.value = query;
      search.dispatchEvent(new Event('input'));
      const results = [...get('edit-city-results').children].map(button => button.textContent);
      check(results.filter(label => label === expected).length === 1, 'unique ' + query);
    }
    get('language').value = 'ar';
    get('language').dispatchEvent(new Event('change'));
    for (const query of ['القاهرة', 'دبي']) {
      search.value = query;
      search.dispatchEvent(new Event('input'));
      const results = [...get('edit-city-results').children].map(button => button.textContent);
      check(results.filter(label => label.startsWith(query + '،')).length === 1, 'unique ' + query);
    }
    get('close-picker').click();
    check(summary() && get('city-overlay').hidden, 'cancel');
    document.body.dataset.check = errors.join(',') || 'passed';
  }, 250);
})();
