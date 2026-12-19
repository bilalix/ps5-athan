  function renderEditCities(selected = city.value) {
    city.value = selected;
    setText(selectedCity, cities[selected]?.name ?? 'Custom coordinates');
    editCustom.hidden = selected === 'custom';
    renderCityButtons(editCitySearch, editResults, editCityFeedback, selected, chooseEditCity);
  }

  async function previewEdit() {
    if (form.dataset.view !== 'edit' || !automatic.checked || !cities[city.value]) return;
    const sequence = ++previewSequence;
    setText(feedback, 'Calculating prayer times…');
    try {
      const result = await request('preview', settingsOptions());
      if (sequence !== previewSequence) return;
      if (!Object.values(result.today ?? {}).some(Boolean)) throw new Error('Could not calculate prayer times.');
      showCalculated(result);
      showSchedule(result);
      setText(feedback, 'Preview only. Save to apply.');
    } catch (error) {
      if (sequence !== previewSequence) return;
      showCalculated({today: {}});
      setText(next, 'No upcoming reminder');
      setText(feedback, error.message);
    }
  }

  function openPicker(direct) {
    fromDashboard = direct;
    editCitySearch.value = '';
    renderEditCities();
    overlay.hidden = false;
    main.inert = true;
    document.body.style.overflow = 'hidden';
    document.querySelector('#close-picker').focus();
  }

  function closePicker(selected = false) {
    if (overlay.hidden) return;
    overlay.hidden = true;
    main.inert = false;
    document.body.style.overflow = '';
    if (selected && fromDashboard) showView('edit');
    (fromDashboard && !selected ? dashLocation : locationButton).focus();
  }

  locationButton.addEventListener('click', () => openPicker(false));
  dashLocation.addEventListener('click', () => {
    if (automatic.checked) openPicker(true);
    else showView('edit');
  });
  document.querySelector('#close-picker').addEventListener('click', () => closePicker());
  overlay.addEventListener('click', e => { if (e.target === overlay) closePicker(); });
  overlay.addEventListener('keydown', event => {
    if (event.key === 'Escape') {
      event.preventDefault();
      closePicker();
    } else if (event.key === 'Tab') {
      const controls = Array.from(overlay.querySelectorAll('input,button')).filter(el => !el.hidden);
      const first = controls[0], last = controls[controls.length - 1];
      if (event.shiftKey && event.target === first || !event.shiftKey && event.target === last) {
        event.preventDefault();
        (event.shiftKey ? last : first).focus();
      }
    }
  });
