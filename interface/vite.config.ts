import { defineConfig } from "vite";
import react from "@vitejs/plugin-react";
import path from "path";
// https://vite.dev/config/
export default defineConfig({
  plugins: [react()],

  resolve: {
    alias: {
      "@": path.resolve(__dirname, "./src"),
      "~bootstrap-icons": path.resolve(
        __dirname,
        "node_modules/bootstrap-icons"
      ),
    },
  },
  build: {
    rollupOptions: {
      output: {
        assetFileNames: "[name]-[hash:6][extname]",
        chunkFileNames: "[name]-[hash:6].js",
        entryFileNames: "[name]-[hash:6].js",
      },
    },
  },
});
