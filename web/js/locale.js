  function translate(text) {
    if (root.lang !== 'ar') return text;
    if (Object.prototype.hasOwnProperty.call(ar, text)) return ar[text];
    const scheduled = /^(Fajr|Dhuhr|Asr|Maghrib|Isha) · (.+)$/i.exec(text);
    if (!scheduled) {
      const match = /^(Simulated notification:|Invalid settings for|Enter a valid time for|Set a time before enabling) (fajr|dhuhr|asr|maghrib|isha)\.?$/i.exec(text);
      if (!match) return text;
      const name = match[2][0].toUpperCase() + match[2].slice(1).toLowerCase();
      const labels = {
        'Simulated notification:': 'إشعار تجريبي:',
        'Invalid settings for': 'إعدادات غير صالحة لصلاة',
        'Enter a valid time for': 'أدخل وقتًا صالحًا لصلاة',
        'Set a time before enabling': 'حدّد وقتًا قبل تفعيل تذكير صلاة'
      };
      return labels[match[1]] + ' ' + ar[name];
    }
    const prayer = scheduled[1][0].toUpperCase() + scheduled[1].slice(1).toLowerCase();
    const date = scheduled[2].replace(/\b[A-Za-z]+\b/g, word => dateWords[word] ?? word);
    return ar[prayer] + ' · ' + date;
  }
  function setText(element, text) {
    element.dataset.text = text;
    const translated = translate(text);
    if (element.textContent !== translated) element.textContent = translated;
  }
  function applyLanguage(value) {
    root.lang = value;
    root.dir = value === 'ar' ? 'rtl' : 'ltr';
    language.value = value;
    document.title = translate('Prayer reminders');
    document.querySelectorAll('[data-text]').forEach(element => setText(element, element.dataset.text));
    document.querySelectorAll('[data-label]').forEach(element => {
      const label = element.dataset.label;
      const [, prayer, kind] = /^(Fajr|Dhuhr|Asr|Maghrib|Isha) (time|enabled)$/.exec(label) ?? [];
      element.setAttribute('aria-label', prayer
        ? value === 'ar'
          ? (kind === 'time' ? 'وقت صلاة ' : 'تفعيل تذكير صلاة ') + ar[prayer]
          : kind === 'time' ? prayer + ' time' : 'Enable ' + prayer
        : translate(label));
    });
  }
  language.addEventListener('change', () => {
    applyLanguage(language.value);
    if (!setup.hidden) listSetupCities();
    refreshTimezoneLabels();
    if (form.dataset.view === 'summary') renderDashboard(currentConfig);
    try { localStorage.setItem('adhan-language', language.value); }
    catch { /* The language can still change for this page. */ }
  });

  const theme = document.querySelector('#theme');
  function selectTheme(value) {
    root.dataset.theme = value;
    theme.dataset.label = value === 'light' ? 'Use dark theme' : 'Use light theme';
    theme.setAttribute('aria-label', translate(theme.dataset.label));
  }
  selectTheme(root.dataset.theme === 'light' ? 'light' : 'dark');
  theme.addEventListener('click', () => {
    const value = root.dataset.theme === 'light' ? 'dark' : 'light';
    selectTheme(value);
    try { localStorage.setItem('adhan-theme', value); }
    catch { /* The theme can still change for this page. */ }
  });
