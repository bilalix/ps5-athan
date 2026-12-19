  async function request(path, options) {
    let response, data;
    try {
      response = await fetch('/api/v1/' + path, options);
      data = await response.json();
    } catch {
      throw new Error('Request failed. Try again.');
    }
    if (!response.ok) throw new Error(data.error ?? 'Request failed. Try again.');
    return data;
  }
