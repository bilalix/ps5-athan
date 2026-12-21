  function discardEdit() {
    if (!overlay.hidden) closePicker();
    show(currentConfig);
    showView('summary');
    setText(feedback, '');
    document.querySelector('#change-settings').focus();
  }
  cancelEdit.addEventListener('click', discardEdit);
  window.addEventListener('popstate', () => {
    if (!about.hidden || history.state?.adhanAbout) {
      displayAbout(Boolean(history.state?.adhanAbout));
      return;
    }
    if (form.dataset.view === 'edit' && !cancelEdit.hidden && !stopped) discardEdit();
    else if (history.state?.adhanEdit && form.dataset.view === 'summary' && !stopped)
      showView('edit');
  });
  document.addEventListener('keydown', event => {
    if (event.defaultPrevented || !['Escape', 'BrowserBack', 'GoBack'].includes(event.key)) return;
    if (!about.hidden) {
      event.preventDefault();
      history.back();
      return;
    }
    if (stopped) return;
    if (!overlay.hidden) {
      event.preventDefault();
      closePicker();
    } else if (form.dataset.view === 'edit' && !cancelEdit.hidden) {
      event.preventDefault();
      discardEdit();
    }
  });

  const bells = names.map(name => document.getElementById(name.toLowerCase() + '-enabled'));
  function bellsChanged() {
    return bells.some((bell, i) => bell.checked !== currentConfig.prayers[names[i].toLowerCase()].enabled);
  }
  document.querySelector('#rows').addEventListener('change', async event => {
    if (event.target.type !== 'checkbox' || form.dataset.view !== 'summary' || savingBells || stopped) return;
    savingBells = true;
    const change = document.querySelector('#change-settings');
    change.disabled = dashLocation.disabled = true;
    setText(feedback, '');
    try {
      // A second click during a write stays visible and uses the returned revision.
      while (bellsChanged()) {
        const requested = bells.map(bell => bell.checked);
        const updated = await request('config', settingsOptions());
        if (requested.some((enabled, i) => updated.prayers[names[i].toLowerCase()].enabled !== enabled))
          throw new Error('Request failed. Try again.');
        currentConfig = updated;
        revision = updated.revision;
        showSchedule(updated);
        showCalculated(updated);
      }
    } catch (error) {
      show(currentConfig);
      setText(feedback, error.message);
    } finally {
      savingBells = false;
      change.disabled = dashLocation.disabled = false;
    }
  });
