  const reset = document.querySelector('#reset-settings');
  const confirmation = document.querySelector('#reset-confirmation');
  const confirmReset = document.querySelector('#confirm-reset');
  document.querySelector('#cancel-reset').addEventListener('click', () => {
    confirmation.hidden = true;
    reset.focus();
  });
  reset.addEventListener('click', () => {
    confirmation.hidden = false;
    document.querySelector('#cancel-reset').focus();
  });
  confirmReset.addEventListener('click', async () => {
    confirmReset.disabled = true;
    try {
      show(await request('config/reset', {method: 'POST', headers: {'X-Adhan-Revision': String(revision)}}));
      beginSetup();
      setText(feedback, 'Settings reset. Choose a city to start again.');
      citySearch.focus();
    } catch (error) {
      setText(feedback, error.message);
    } finally {
      confirmReset.disabled = false;
    }
  });

  form.addEventListener('submit', async (event) => {
    event.preventDefault();
    if (form.dataset.view === 'summary' || (form.dataset.view === 'setup' && !setupReady)) return;
    ++previewSequence;
    save.disabled = true;
    try {
      show(await request('config', settingsOptions()));
      if (hasPreview) showView('summary');
      setText(feedback, 'Settings saved.');
    } catch (error) {
      setText(feedback, error.message);
    } finally {
      save.disabled = form.dataset.view === 'setup' && !setupReady;
    }
  });

  document.querySelector('#test').addEventListener('click', async (event) => {
    const button = event.currentTarget;
    button.disabled = true;
    try {
      const result = await request('test/notification', {
        method: 'POST', headers: {'X-Adhan-Language': root.lang}
      });
      setText(preview, result.simulated ? 'Simulated notification: Athan test' : '');
      setText(feedback, result.message);
    } catch (error) {
      setText(feedback, error.message);
    } finally {
      button.disabled = false;
    }
  });
  async function load() {
    const browser = await request('browser');
    settingsWire = browser.settingsWire === true;
    if (browser.cities && !Object.keys(cities).length) {
      cities = browser.cities;
      for (const info of Object.values(cities)) {
        if (info.nameAr) ar[info.name] = info.nameAr;
        // Old settings still resolve by name, but only GeoNames IDs enter search.
        if (info.legacy) Object.defineProperty(cities, info.legacy, {value: info});
      }
      renderEditCities();
      document.querySelector('#automatic-option').hidden = false;
    }
    nativeScheduling = browser.scheduling === true;
    if (settingsWire) setText(document.querySelector('#mode'), browser.persistentService
      ? 'Saved on this PS5'
      : nativeScheduling ? 'PS5 reminder test · Runs for three minutes' : 'PS5 settings test · Saves to this console');
    if (browser.persistentService) setText(stop, 'Stop Adhan');
    stop.hidden = !settingsWire;
    pairForm.hidden = browser.authenticated;
    form.hidden = !browser.authenticated;
    forget.hidden = !browser.pairing;
    hasPreview = browser.preview === true && Object.keys(cities).length > 0;
    if (browser.authenticated) {
      extendedSearch = browser.citySearch === true;
      const config = await request('config');
      const saved = config.calculation?.city;
      if (extendedSearch && saved && saved !== 'custom' && !cities[saved])
        await fetchCities({'X-City-ID': saved});
      show(config);
      reset.hidden = !hasPreview;
      if (hasPreview && !currentConfig.timezone) beginSetup();
      else if (hasPreview) showView('summary');
    } else setText(next, 'Pair this browser to view the schedule');
  }
  pairForm.addEventListener('submit', async (event) => {
    event.preventDefault();
    const button = event.submitter;
    button.disabled = true;
    try {
      await request('pair', {method: 'POST', headers: {'X-Adhan-Code': pairCode.value.toLowerCase()}});
      pairCode.value = '';
      setText(pairFeedback, '');
      await load();
      setText(feedback, 'Browser paired.');
    } catch (error) {
      setText(pairFeedback, error.message);
    } finally {
      button.disabled = false;
    }
  });
  stop.addEventListener('click', async () => {
    try {
      const result = await request('service/stop', {method: 'POST'});
      stopped = true;
      setText(next, 'Adhan is stopped');
      showServiceStatus('');
      for (const button of form.querySelectorAll('button,input')) button.disabled = true;
      setText(feedback, result.message);
    } catch (error) {
      setText(feedback, error.message);
    }
  });
  forget.addEventListener('click', async () => {
    if (!confirm(translate('Forget every paired browser, including this one?'))) return;
    try {
      await request('pair/forget', {method: 'POST'});
      await load();
      setText(pairFeedback, 'Browsers forgotten. Open a new pairing window to pair again.');
    } catch (error) {
      setText(feedback, error.message);
    }
  });
  load().catch(() => { setText(next, 'Could not load Adhan settings'); });
  setInterval(async () => {
    if (form.hidden || stopped || savingBells || refreshing || (hasPreview && form.dataset.view !== 'summary') || (settingsWire && !nativeScheduling)) return;
    refreshing = true;
    const displayedRevision = revision;
    try {
      const [status, config] = await Promise.all([
        request('status', {cache: 'no-store'}),
        request('config', {cache: 'no-store'})
      ]);
      if (savingBells || stopped || !overlay.hidden || form.hidden || (hasPreview && form.dataset.view !== 'summary') || displayedRevision !== revision) return;
      if (config.revision !== revision) {
        await load();
        return;
      }
      currentConfig = config;
      showSchedule(config);
      showCalculated(config);
      showServiceStatus(status.message === 'Waiting for a reminder.' ? '' : status.message);
    } catch {
      if (!stopped && !form.hidden) {
        setText(next, 'Reminder status unavailable');
        showServiceStatus('Cannot reach Adhan. Reopen it from Media if the service has stopped.');
      }
    } finally {
      refreshing = false;
    }
  }, 3000);
