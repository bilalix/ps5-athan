  function showMode() {
    const active = automatic.checked;
    locationFields.hidden = locationFields.disabled = !active;
    highLatitude.parentElement.hidden = !active;
    coordinates.hidden = city.value !== 'custom';
    latitude.required = longitude.required = active && !coordinates.hidden;
    for (const name of names) {
      const id = name.toLowerCase();
      const readOnly = form.dataset.view === 'summary';
      document.getElementById(id + '-time').hidden = active || readOnly;
      document.getElementById(id + '-calculated').hidden = !active && !readOnly;
    }
    showTimezone();
    const hint = active
      ? city.value === 'custom' ? 'Enter latitude and longitude, choose the timezone, then save to calculate prayer times.' : ''
      : 'Choose a timezone, enter your prayer times, then use the bells to enable the reminders you want.';
    modeHint.hidden = !hint || form.dataset.view !== 'edit';
    setText(modeHint, hint);
  }
  automatic.addEventListener('change', () => {
    showMode();
    ++previewSequence;
    if (automatic.checked && cities[city.value]) previewEdit();
    else if (currentConfig) {
      showCalculated(currentConfig);
      showSchedule(currentConfig);
      setText(feedback, '');
    }
  });

  function showCalculated(config) {
    for (const name of names) {
      const id = name.toLowerCase();
      setText(document.getElementById(id + '-calculated'),
        config.today ? config.today[id] ?? 'Unavailable today' :
          automatic.checked ? 'Save to calculate' : config.prayers[id].time || 'No time set');
    }
  }

  const dashboard = document.querySelector('#dashboard');
  const cancelEdit = document.querySelector('#cancel-edit');
  const overlay = document.querySelector('#city-overlay');
  const locationButton = document.querySelector('#choose-location');
  const dashLocation = document.querySelector('#dash-location');
  const main = document.querySelector('main');
  let fromDashboard = false;

  function renderDashboard(config) {
    const place = cities[config.calculation?.city]?.name ?? localizedZone(config.timezone);
    setText(document.querySelector('#dash-city'), place);
    const match = /^(fajr|dhuhr|asr|maghrib|isha) .*?(\d\d:\d\d)/i.exec(config.next ?? '');
    const prayer = names.find(name => name.toLowerCase() === match?.[1].toLowerCase());
    setText(document.querySelector('#dash-name'), prayer ?? next.dataset.text);
    document.querySelector('#dash-time').textContent = match?.[2] ?? '';
    for (const name of names) {
      const row = document.getElementById(name.toLowerCase() + '-enabled').closest('.row');
      row.classList.toggle('active', name === prayer);
    }
    const minutes = Math.ceil(config.nextSeconds / 60);
    let remaining = '';
    if (match && minutes >= 0) {
      const h = Math.floor(minutes / 60), m = minutes % 60;
      remaining = root.lang === 'ar'
        ? '\u0628\u0639\u062f ' + (h ? h + ' \u0633 ' : '') + m + ' \u062f'
        : 'In ' + (h ? h + ' hr ' : '') + m + ' min';
    }
    document.querySelector('#countdown').textContent = remaining;
  }

  function showSchedule(config) {
    const enabled = Object.values(config.prayers).some(prayer => prayer.enabled);
    const message = config.next ?? (!enabled ? 'All prayer reminders are off' :
      settingsWire && !nativeScheduling ? 'Scheduling is off in this test' : 'No upcoming reminder');
    setText(next, message);
    if (form.dataset.view === 'summary') renderDashboard(config);
  }

  function showServiceStatus(message) {
    const dashStatus = document.querySelector('#dash-status');
    dashStatus.hidden = !message;
    setText(dashStatus, message);
    serviceStatus.hidden = !message;
    setText(serviceStatus, message);
  }

  function show(config) {
    ++previewSequence;
    currentConfig = config;
    revision = config.revision;
    selectTimezone(config.timezone);
    automatic.checked = config.mode === 'automatic';
    editCitySearch.value = '';
    renderEditCities(config.calculation?.city ?? 'custom');
    if (config.calculation) {
      const spec = config.calculation;

      latitude.value = spec.latitude;
      longitude.value = spec.longitude;
      method.value = spec.method;
      asr.value = spec.asr;
      highLatitude.value = spec.high_latitude ?? 'none';
    }
    showMode();
    showCalculated(config);
    for (const [id, prayer] of Object.entries(config.prayers)) {
      document.getElementById(id + '-time').value = prayer.time;
      document.getElementById(id + '-enabled').checked = prayer.enabled;
    }
    showSchedule(config);
    save.disabled = false;
  }

  function settingsOptions() {
    const prayers = Object.fromEntries(names.map(name => {
      const id = name.toLowerCase();
      return [id, {time: document.getElementById(id + '-time').value,
                   enabled: document.getElementById(id + '-enabled').checked}];
    }));
    if (!automatic.checked) {
      const rows = Object.values(prayers);
      if (!rows.some(prayer => prayer.time))
        throw new Error('Enter at least one prayer time or enable automatic calculation.');
      if (rows.some(prayer => prayer.enabled && !prayer.time))
        throw new Error('Set a time for each enabled prayer.');
    }
    const zone = selectedCityZone() ??
      (timezoneChoice.value === otherZone.value ? timezone.value.trim() : timezoneChoice.value);
    if (settingsWire) {
      try { new Intl.DateTimeFormat('en', {timeZone: zone}); }
      catch { throw new Error('Enter a timezone such as Europe/London.'); }
    }
    const rows = Object.values(prayers);
    const enabled = rows.reduce((mask, prayer, i) => mask | (prayer.enabled ? 1 << i : 0), 0);
    const wire = [revision, zone, enabled, ...rows.map(prayer => prayer.time)];
    if (settingsWire && automatic.checked) {
      const custom = city.value === 'custom';
      wire.push(city.value, custom ? latitude.valueAsNumber : 0, custom ? longitude.valueAsNumber : 0,
        method.value, asr.value, highLatitude.value);
    }
    const options = settingsWire
      ? {headers: {'X-Adhan-Settings': wire.join('|')}}
      : {headers: {'Content-Type': 'application/json'}, body: JSON.stringify({timezone: zone, prayers, revision,
        mode: automatic.checked ? 'automatic' : 'manual',
        calculation: automatic.checked ? {city: city.value, latitude: latitude.valueAsNumber,
          longitude: longitude.valueAsNumber, method: method.value, asr: Number(asr.value),
          high_latitude: highLatitude.value} : null})};
    return {method: 'PUT', ...options};
  }

  // Give browser Back a real in-page destination when editing a saved setup.
  function showView(view) {
    const previous = form.dataset.view;
    form.dataset.view = view;
    if (view === 'edit' && previous === 'summary' && !history.state?.adhanEdit) {
      history.pushState({adhanEdit: true}, '');
    } else if (view !== 'edit' && history.state?.adhanEdit) {
      history.back();
    }
    dashboard.hidden = view !== 'summary';
    document.querySelector('.next').hidden = view === 'summary';
    cancelEdit.hidden = view !== 'edit' || !hasPreview || !currentConfig?.timezone;
    document.querySelector('#advanced').open = false;
    if (view === 'summary') showSchedule(currentConfig);
    form.dataset.ready = String(setupReady);
    setup.hidden = view !== 'setup';
    backToCity.hidden = view !== 'edit' || !hasPreview || Boolean(currentConfig?.timezone);
    setText(save, view === 'setup' ? 'Start reminders' : 'Save');
    save.disabled = view === 'setup' && !setupReady;

    if (view !== 'edit') document.querySelector('#reset-confirmation').hidden = true;
    showMode();
  }

  function beginSetup() {
    ++previewSequence;
    chosenCity = '';
    setupReady = false;
    automatic.checked = false;
    renderEditCities('custom');
    citySearch.value = '';
    latitude.value = longitude.value = '';
    method.value = 'mwl';
    asr.value = '1';
    highLatitude.value = 'none';
    for (const name of names) document.getElementById(name.toLowerCase() + '-enabled').checked = true;
    listSetupCities();
    setText(next, 'Select a city to see your prayer times');
    showServiceStatus('');
    showView('setup');
  }
