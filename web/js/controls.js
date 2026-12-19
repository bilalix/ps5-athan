  const form = document.querySelector('#settings');
  const setup = document.querySelector('#setup');
  const citySearch = document.querySelector('#city-search');
  const cityResults = document.querySelector('#city-results');
  const setupCity = document.querySelector('#setup-city');
  const modeHint = document.querySelector('#mode-hint');
  const backToCity = document.querySelector('#back-to-city');
  let hasPreview = false;
  let currentConfig;
  let previewSequence = 0;
  let chosenCity = '';
  let setupReady = false;
  const pairForm = document.querySelector('#pair');
  const pairCode = document.querySelector('#pair-code');
  const pairFeedback = document.querySelector('#pair-feedback');
  const forget = document.querySelector('#forget');
  const stop = document.querySelector('#stop');
  const timezone = document.querySelector('#timezone');
  const timezoneChoice = document.querySelector('#timezone-choice');
  const timezoneFields = document.querySelector('#timezone-fields');
  const customTimezone = document.querySelector('#custom-timezone');
  const timezoneResults = document.querySelector('#timezone-results');
  const timezoneFeedback = document.querySelector('#timezone-feedback');
  const cityTimezone = document.querySelector('#city-timezone');
  const cityZoneName = document.querySelector('#city-zone-name');
  const next = document.querySelector('#next');
  const feedback = document.querySelector('#feedback');
  const preview = document.querySelector('#preview');
  const save = form.querySelector('[type=submit]');
  const automatic = document.querySelector('#automatic');
  const locationFields = document.querySelector('#location');
  const coordinates = document.querySelector('#coordinates');
  const city = document.querySelector('#city');
  const editResults = document.querySelector('#edit-city-results');
  const editCustom = document.querySelector('#edit-custom');
  const selectedCity = document.querySelector('#selected-city');
  const editCitySearch = document.querySelector('#edit-city-search');
  const editCityFeedback = document.querySelector('#edit-city-feedback');
  const latitude = document.querySelector('#latitude');
  const longitude = document.querySelector('#longitude');
  const method = document.querySelector('#method');
  const asr = document.querySelector('#asr');
  const highLatitude = document.querySelector('#high-latitude');
  const names = ['Fajr', 'Dhuhr', 'Asr', 'Maghrib', 'Isha'];
  let revision;
  const serviceStatus = document.querySelector('#service-status');
  let refreshing = false;
  let savingBells = false;
  let settingsWire = false;
  let nativeScheduling = false;
  let stopped = false;
  let cities = {};

  for (const name of names) {
    const id = name.toLowerCase();
    const row = document.createElement('div');
    row.className = 'row';
    row.innerHTML = `<label for="${id}-time" data-text="${name}">${name}</label>
      <span><input type="time" id="${id}-time" dir="ltr" data-label="${name} time">
      <output id="${id}-calculated" dir="auto" hidden></output></span>
      <label class="bell-toggle"><input type="checkbox" id="${id}-enabled" data-label="${name} enabled">
      <span class="bell-icon" aria-hidden="true"><span class="bell-rim"></span><span class="bell-slash"></span></span></label>`;
    document.querySelector('#rows').append(row);
  }
  const commonZones = [
    'Europe/London', 'Asia/Riyadh', 'Asia/Dubai', 'Africa/Cairo', 'Europe/Paris',
    'Europe/Istanbul', 'Asia/Karachi', 'America/New_York', 'UTC'
  ];
  const zoneAliases = {
    'Europe/London': 'UK Britain لندن بريطانيا',
    'Asia/Riyadh': 'Saudi Arabia الرياض السعودية',
    'Asia/Dubai': 'United Arab Emirates دبي الإمارات',
    'Africa/Cairo': 'Egypt القاهرة مصر',
    'Africa/Casablanca': 'Morocco الدار البيضاء المغرب',
    'Africa/Algiers': 'Algeria الجزائر',
    'Africa/Tunis': 'Tunisia تونس',
    'Asia/Qatar': 'Doha الدوحة قطر',
    'Asia/Kuwait': 'الكويت',
    'Asia/Muscat': 'Oman مسقط عمان',
    'Asia/Baghdad': 'Iraq بغداد العراق',
    'Asia/Amman': 'Jordan عمّان الأردن',
    'Asia/Beirut': 'Lebanon بيروت لبنان',
    'Europe/Istanbul': 'Turkey إسطنبول تركيا',
    'Europe/Paris': 'France باريس فرنسا',
    'Asia/Karachi': 'Pakistan كراتشي باكستان',
    'America/New_York': 'US نيويورك'
  };
  const zoneCities = JSON.parse(document.querySelector('#arabic-zone-cities').textContent);
  const zoneRegions = {
    Africa:'أفريقيا', America:'الأمريكتان', Antarctica:'القارة القطبية الجنوبية',
    Arctic:'القطب الشمالي', Asia:'آسيا', Atlantic:'المحيط الأطلسي',
    Australia:'أستراليا', Europe:'أوروبا', Indian:'المحيط الهندي', Pacific:'المحيط الهادئ'
  };

  function localizedZone(zone) {
    if (root.lang !== 'ar' || !zone) return zone;
    if (zone === 'UTC' || zone === 'Etc/UTC') return 'التوقيت العالمي المنسّق';
    let canonical = zone;
    if (!zoneCities[zone]) {
      try { canonical = new Intl.DateTimeFormat('ar', {timeZone: zone}).resolvedOptions().timeZone; }
      catch { /* Preserve typed identifiers unknown to this browser. */ }
    }
    const cityLabel = zoneCities[zone] ?? zoneCities[canonical];
    if (!cityLabel) {
      try {
        return new Intl.DateTimeFormat('ar', {timeZone: zone, timeZoneName: 'longGeneric'})
          .formatToParts(new Date()).find(part => part.type === 'timeZoneName')?.value ?? zone;
      } catch { return zone; }
    }
    const region = zoneRegions[canonical.split('/')[0]];
    return region ? region + ' / ' + cityLabel : cityLabel;
  }

  const otherZone = new Option('', '__custom__');
  setText(otherZone, 'Search for a timezone…');
  const zones = new Set([...commonZones, ...Object.keys(zoneAliases), ...(Intl.supportedValuesOf?.('timeZone') ?? [])]);
  for (const zone of commonZones) timezoneChoice.add(new Option(localizedZone(zone), zone));
  timezoneChoice.add(otherZone);
  let extraZone;
  applyLanguage(root.lang);

  function selectTimezone(zone) {
    if (extraZone) extraZone.remove();
    extraZone = undefined;
    if (!commonZones.includes(zone)) {
      extraZone = new Option(localizedZone(zone), zone);
      timezoneChoice.add(extraZone, otherZone);
    }
    timezoneChoice.value = zone;
    timezone.value = zone;
    timezoneResults.replaceChildren();
    setText(timezoneFeedback, '');
  }

  function searchTimezones() {
    timezoneResults.replaceChildren();
    const words = timezone.value.trim().toLowerCase().split(/[\s/_-]+/).filter(Boolean);
    if (words.join('').length < 2) {
      setText(timezoneFeedback, 'Type at least two characters to search.');
      return;
    }
    const matches = [...zones].filter(zone => {
      const searchText = (zone.replace(/[/_]/g, ' ') + ' ' + (zoneAliases[zone] ?? '') + ' ' + (zoneCities[zone] ?? '') + ' ' + localizedZone(zone)).toLowerCase();
      return words.every(word => searchText.includes(word));
    }).slice(0, 5);
    for (const zone of matches) {
      const row = document.createElement('li');
      const choice = document.createElement('button');
      choice.type = 'button';
      choice.dir = 'auto';
      choice.textContent = localizedZone(zone);
      choice.addEventListener('click', () => {
        selectTimezone(zone);
        showTimezone();
        timezoneChoice.focus();
      });
      row.append(choice);
      timezoneResults.append(row);
    }
    setText(timezoneFeedback, matches.length ? '' : 'No matches. You can enter a full timezone name.');
  }
  timezone.addEventListener('input', searchTimezones);

  function refreshTimezoneLabels() {
    for (const option of timezoneChoice.options)
      if (option !== otherZone) option.textContent = localizedZone(option.value);
    showTimezone();
    if (!customTimezone.hidden) searchTimezones();
  }

  function selectedCityZone() {
    return automatic.checked ? cities[city.value]?.timezone : undefined;
  }

  function showTimezone() {
    const cityZone = selectedCityZone();
    cityTimezone.hidden = !cityZone;
    timezoneFields.hidden = Boolean(cityZone);
    timezoneChoice.disabled = Boolean(cityZone);
    if (cityZone) cityZoneName.textContent = localizedZone(cityZone);
    const custom = !cityZone && timezoneChoice.value === otherZone.value;
    customTimezone.hidden = timezone.disabled = !custom;
    timezone.required = custom;
  }
  timezoneChoice.addEventListener('change', () => {
    const searching = timezoneChoice.value === otherZone.value;
    if (searching) {
      timezone.value = '';
      searchTimezones();
    }
    showTimezone();
    if (searching && !timezone.disabled) timezone.focus();
  });
