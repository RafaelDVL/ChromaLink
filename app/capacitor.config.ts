import type { CapacitorConfig } from '@capacitor/cli';

const config: CapacitorConfig = {
  appId: 'io.ionic.starter',
  appName: 'ChromaLink',
  webDir: 'www',
  // The ESP32 API is plain HTTP. Capacitor's default https://localhost
  // origin would block those requests as mixed content, so serve the app
  // itself over http:// too.
  server: {
    androidScheme: 'http',
  },
};

export default config;
