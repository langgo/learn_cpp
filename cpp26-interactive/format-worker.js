const assetVersion = new URL(import.meta.url).searchParams.get('v');
let ready;

function assetUrl(path) {
  const url = new URL(path, import.meta.url);
  if (assetVersion) url.searchParams.set('v', assetVersion);
  return url;
}

async function initialize() {
  const modulePath = assetVersion ? './generated/clang-format-web.js' : './vendor/clang-format/clang-format-web.js';
  const [api, { formatCpp }, style] = await Promise.all([
    import(assetUrl(modulePath).href),
    import(assetUrl('./scripts/cpp-source.mjs').href),
    fetch(assetUrl('./.clang-format')).then(response => {
      if (!response.ok) throw new Error('无法加载课程格式化规则');
      return response.text();
    })
  ]);
  await api.default(assetUrl('./vendor/clang-format/clang-format.wasm'));
  return { api, formatCpp, style };
}

self.onmessage = async ({ data }) => {
  let formatter;
  try {
    formatter = await (ready ??= initialize());
  } catch (error) {
    self.postMessage({ id:data.id, error:error.message, initializationFailed:true });
    return;
  }
  try {
    const { api, formatCpp, style } = formatter;
    const result = formatCpp(api, data.source, 'main.cpp', style);
    self.postMessage({ id:data.id, result, version:api.version() });
  } catch (error) {
    self.postMessage({ id:data.id, error:error.message });
  }
};
