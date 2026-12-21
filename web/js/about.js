  const about = document.querySelector('#about');
  const openAbout = document.querySelector('#open-about');
  const closeAbout = document.querySelector('#close-about');
  const homePage = document.querySelector('main');
  function displayAbout(visible) {
    homePage.hidden = visible;
    about.hidden = !visible;
    document.title = translate(visible ? 'About & Licences' : 'Prayer reminders');
    if (visible) {
      window.scrollTo(0, 0);
      closeAbout.focus();
    } else openAbout.focus();
  }
  openAbout.addEventListener('click', () => {
    history.pushState({...history.state, adhanAbout: true}, '');
    displayAbout(true);
  });
  closeAbout.addEventListener('click', () => history.back());
