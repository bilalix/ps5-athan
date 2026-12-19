  try {
    if (localStorage.getItem('adhan-language') === 'en') {
      document.documentElement.lang = 'en';
      document.documentElement.dir = 'ltr';
    }
    if (localStorage.getItem('adhan-theme') === 'light') document.documentElement.dataset.theme = 'light';
  } catch { /* The default remains available without browser storage. */ }
