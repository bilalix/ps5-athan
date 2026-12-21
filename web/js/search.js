  function normalizeSearch(text) {
    return text.normalize('NFD').toLowerCase().replace(/[\u0300-\u036f\u064b-\u065f\u0640]/g, '')
      .replace(/[أإآ]/g, 'ا').replace(/\u0649/g, '\u064a').replace(/\u0629/g, '\u0647').replace(/[^\p{L}\p{N}]+/gu, ' ').trim();
  }

  let extendedSearch = false;
  async function fetchCities(headers) {
    const response = await fetch('/api/v1/cities', {headers});
    if (!response.ok) throw new Error('Request failed. Try again.');
    const text = await response.text();
    for (const row of text.split('\n').filter(Boolean)) {
      const [id, , , timezone, name, arabic, country, territory, keywords] = row.split('\t');
      const info = {timezone, name: name + ', ' + country,
        nameAr: (arabic || name) + '\u060c ' + territory, keywords};
      cities[id] = info;
      ar[info.name] = info.nameAr;
    }
  }

  function searchOnInput(field, render, feedback) {
    let timer;
    field.addEventListener('input', () => {
      clearTimeout(timer);
      const query = normalizeSearch(field.value);
      render();
      if (!extendedSearch || !query) return;
      const bytes = new TextEncoder().encode(query);
      if (bytes.length > 256 || query.split(' ').length > 16) return;
      const hex = Array.from(bytes, b => b.toString(16).padStart(2, '0')).join('');
      timer = setTimeout(async () => {
        try {
          await fetchCities({'X-City-Search': hex});
          if (normalizeSearch(field.value) === query) render();
        } catch {
          if (normalizeSearch(field.value) === query) setText(feedback, 'Request failed. Try again.');
        }
      }, 180);
    });
  }

  // One missing, extra or substituted character in a longer city name.
  function nearCity(query, label) {
    if (!label || query[0] !== label[0] || Math.abs(query.length - label.length) > 1) return false;
    const a = Array.from(query), b = Array.from(label);
    let i = 0;
    while (i < a.length && a[i] === b[i]) i++;
    return a.slice(i + Number(a.length >= b.length)).join('') ===
      b.slice(i + Number(b.length >= a.length)).join('');
  }

  function matchingCities(query) {
    const terms = normalizeSearch(query).split(' ').filter(Boolean);
    if (!terms.length) return Object.entries(cities);
    const aliases = {
      london: 'United Kingdom Britain بريطانيا',
      birmingham: 'United Kingdom Britain بريطانيا برمنغهام',
      edinburgh: 'United Kingdom Britain Scotland بريطانيا اسكتلندا',
      casablanca: 'Casa Dar el Beida الدار البيضاء كازابلانكا المغرب',
      dubai: 'United Arab Emirates دولة الامارات',
      riyadh: 'Saudi KSA المملكة العربية السعودية'
    };
    const ranked = [];
    const phrase = terms.join(' ');
    const fuzzy = terms.length === 1 && Array.from(phrase).length >= 5;
    for (const [id, info] of Object.entries(cities)) {
      const labels = [normalizeSearch(info.name.split(',')[0]),
        normalizeSearch((info.nameAr ?? ar[info.name] ?? '').split('،')[0])];
      if (info.keywords) labels.push(...info.keywords.split('|').slice(0, -1));
      const matchText = normalizeSearch([info.name, info.nameAr, ar[info.name], id, aliases[info.legacy ?? id], info.keywords, info.name.endsWith(', United Kingdom') ? 'UK Britain' : ''].filter(Boolean).join(' '));
      let rank;
      if (terms.every(term => matchText.includes(term))) {
        rank = labels.includes(phrase) ? 0 : labels.some(label => label.startsWith(phrase)) ? 1 : 2;
      } else if (fuzzy && labels.some(label => nearCity(phrase, label))) {
        rank = 3;
      } else continue;
      ranked.push({id, info, rank});
    }
    ranked.sort((a, b) => a.rank - b.rank);
    return ranked.map(({id, info}) => [id, info]);
  }

  function searchHint(matches, query, limit) {
    if (!matches.length) return 'This city is not in the offline list. Try another city or use custom coordinates.';
    return query.trim() && matches.length > limit ? 'More cities match. Type more to narrow the results.' : '';
  }

  function renderCityButtons(field, results, hint, selected, choose) {
    const matches = matchingCities(field.value);
    results.replaceChildren();
    for (const [id, info] of matches.slice(0, 8)) {
      const button = document.createElement('button');
      button.type = 'button';
      setText(button, info.name);
      button.setAttribute('aria-pressed', String(id === selected));
      button.addEventListener('click', () => choose(id, button));
      results.append(button);
    }
    setText(hint, searchHint(matches, field.value, 8));
  }
