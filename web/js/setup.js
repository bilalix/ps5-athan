  function chooseEditCity(id, button) {
    closePicker(true);
    city.value = id;
    setText(selectedCity, cities[id].name);
    editCustom.hidden = false;
    for (const item of editResults.children) item.setAttribute('aria-pressed', String(item === button));
    showMode();
    previewEdit();
  }

  editCustom.addEventListener('click', () => {
    closePicker(true);
    ++previewSequence;
    editCitySearch.value = '';
    renderEditCities('custom');
    showMode();
    showCalculated({});
    setText(feedback, '');
    showSchedule(currentConfig);
    latitude.focus();
  });
  for (const input of [method, asr, highLatitude]) input.addEventListener('change', previewEdit);
  editCitySearch.addEventListener('keydown', event => {
    if (event.key === 'Enter') {
      event.preventDefault();
      editResults.firstElementChild?.focus();
    }
  });
  searchOnInput(editCitySearch, () => renderEditCities(), editCityFeedback);

  function listSetupCities() {
    renderCityButtons(citySearch, cityResults, setupCity, chosenCity, chooseSetupCity);
  }
  searchOnInput(citySearch, listSetupCities, setupCity);

  async function chooseSetupCity(id, button) {
    const sequence = ++previewSequence;
    chosenCity = id;
    for (const option of cityResults.children) option.setAttribute('aria-pressed', String(option === button));
    setupReady = false;
    showView('setup');
    setText(setupCity, 'Calculating prayer times…');
    automatic.checked = true;
    renderEditCities(id);
    showMode();
    try {
      const result = await request('preview', settingsOptions());
      if (sequence !== previewSequence) return;
      if (!Object.values(result.today ?? {}).some(Boolean)) throw new Error('Could not calculate prayer times.');
      showCalculated(result);
      showSchedule(result);
      setText(setupCity, cities[id].name);
      setupReady = true;
      showView('setup');
    } catch (error) {
      if (sequence === previewSequence) {
        setText(setupCity, error.message);
        setText(next, 'Select a city to see your prayer times');
      }
    }
  }

  function openAlternateSetup(calculate) {
    ++previewSequence;
    automatic.checked = calculate;
    if (calculate) renderEditCities('custom');
    for (const name of names) document.getElementById(name.toLowerCase() + '-enabled').checked = calculate;
    showCalculated(currentConfig);
    showView('edit');
    setText(next, 'No upcoming reminder');
  }
  document.querySelector('#manual-setup').addEventListener('click', () => openAlternateSetup(false));
  document.querySelector('#coordinates-setup').addEventListener('click', () => openAlternateSetup(true));
  backToCity.addEventListener('click', beginSetup);
  document.querySelector('#change-settings').addEventListener('click', () => showView('edit'));
