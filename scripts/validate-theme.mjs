#!/usr/bin/env node
// Zero-dependency validation script for the Dark Theme extension.
// Run with: npm run validate

import { readFileSync, existsSync } from 'node:fs';
import { dirname, resolve } from 'node:path';
import { fileURLToPath } from 'node:url';

const root = resolve(dirname(fileURLToPath(import.meta.url)), '..');
const errors = [];
const warnings = [];

function fail(message) {
  errors.push(message);
}

function warn(message) {
  warnings.push(message);
}

function readJson(relativePath) {
  const file = resolve(root, relativePath);
  if (!existsSync(file)) {
    fail(`Missing file: ${relativePath}`);
    return null;
  }
  const text = readFileSync(file, 'utf8');
  try {
    return JSON.parse(text);
  } catch (error) {
    fail(`${relativePath} is not valid strict JSON: ${error.message}`);
    return null;
  }
}

// ---------------------------------------------------------------------------
// Manifest checks
// ---------------------------------------------------------------------------
const manifest = readJson('package.json');
if (manifest) {
  const required = [
    'name',
    'displayName',
    'description',
    'version',
    'publisher',
    'license',
    'engines',
    'categories',
    'contributes'
  ];
  for (const key of required) {
    if (manifest[key] === undefined || manifest[key] === '') {
      fail(`package.json: missing required field "${key}"`);
    }
  }

  if (manifest.name && !/^[a-z0-9][a-z0-9-]*$/.test(manifest.name)) {
    fail('package.json: "name" must be lowercase, hyphenated and URL friendly');
  }
  if (!/^\d+\.\d+\.\d+$/.test(manifest.version ?? '')) {
    fail('package.json: "version" must follow semantic versioning (x.y.z)');
  }
  if (manifest.engines?.vscode === undefined) {
    fail('package.json: "engines.vscode" is required');
  }
  if (!Array.isArray(manifest.categories) || !manifest.categories.includes('Themes')) {
    fail('package.json: "categories" must include "Themes"');
  }

  for (const field of ['icon', 'readme', 'changelog']) {
    const value = manifest[field];
    if (typeof value === 'string' && !existsSync(resolve(root, value))) {
      fail(`package.json: "${field}" points to a missing file: ${value}`);
    }
  }

  const themes = manifest.contributes?.themes;
  if (!Array.isArray(themes) || themes.length === 0) {
    fail('package.json: contributes.themes must contain at least one theme');
  } else {
    const allowedUiThemes = new Set(['vs', 'vs-dark', 'hc-black', 'hc-light']);
    for (const theme of themes) {
      if (!theme.label) fail('package.json: theme entry is missing "label"');
      if (!allowedUiThemes.has(theme.uiTheme)) {
        fail(`package.json: theme "${theme.label}" has invalid uiTheme "${theme.uiTheme}"`);
      }
      if (!theme.path) {
        fail(`package.json: theme "${theme.label}" is missing "path"`);
      } else {
        if (!theme.path.endsWith('-color-theme.json')) {
          warn(`package.json: theme path "${theme.path}" should end with "-color-theme.json"`);
        }
        if (!existsSync(resolve(root, theme.path))) {
          fail(`package.json: theme path does not exist: ${theme.path}`);
        }
      }
    }
  }
}

// ---------------------------------------------------------------------------
// Theme file checks
// ---------------------------------------------------------------------------
function readThemeFromManifest() {
  const themePath = manifest?.contributes?.themes?.[0]?.path;
  if (!themePath) return null;
  return readJson(themePath);
}

const theme = readThemeFromManifest();

const HEX_COLOR = /^#(?:[0-9a-fA-F]{3}|[0-9a-fA-F]{4}|[0-9a-fA-F]{6}|[0-9a-fA-F]{8})$/;
const HEX_COLOR_NO_ALPHA = /^#(?:[0-9a-fA-F]{3}|[0-9a-fA-F]{6})$/;

function checkColor(where, value, { allowAlpha = true } = {}) {
  if (typeof value !== 'string') {
    fail(`${where}: color must be a string, got ${typeof value}`);
    return;
  }
  const pattern = allowAlpha ? HEX_COLOR : HEX_COLOR_NO_ALPHA;
  if (!pattern.test(value)) {
    fail(`${where}: invalid color "${value}"`);
  }
}

function splitSelectors(rawScope) {
  const scopes = Array.isArray(rawScope) ? rawScope : [rawScope];
  const result = [];
  for (const scope of scopes) {
    if (typeof scope !== 'string') {
      fail(`tokenColors: scope must be a string or array of strings`);
      continue;
    }
    for (const part of scope.split(',')) {
      const trimmed = part.trim();
      if (trimmed) result.push(trimmed);
    }
  }
  return result;
}

function toRgb(hex) {
  let value = hex.slice(1);
  if (value.length === 3 || value.length === 4) {
    value = value.slice(0, 3).split('').map((c) => c + c).join('');
  }
  return [0, 2, 4].map((i) => parseInt(value.slice(i, i + 2), 16) / 255);
}

function luminance(hex) {
  const [r, g, b] = toRgb(hex).map((channel) =>
    channel <= 0.04045 ? channel / 12.92 : ((channel + 0.055) / 1.055) ** 2.4
  );
  return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}

function contrastRatio(a, b) {
  const la = luminance(a);
  const lb = luminance(b);
  const [hi, lo] = la > lb ? [la, lb] : [lb, la];
  return (hi + 0.05) / (lo + 0.05);
}

if (theme) {
  if (typeof theme.name !== 'string' || !theme.name) {
    fail('theme: missing "name"');
  }
  if (theme.semanticHighlighting !== true) {
    warn('theme: "semanticHighlighting" is not set to true; semantic tokens will stay disabled when editor.semanticHighlighting.enabled = "configuredByTheme"');
  }

  if (!theme.colors || typeof theme.colors !== 'object' || Array.isArray(theme.colors)) {
    fail('theme: missing "colors" object');
  } else {
    const colorKeys = Object.keys(theme.colors);
    if (colorKeys.length === 0) fail('theme: "colors" is empty');
    for (const [key, value] of Object.entries(theme.colors)) {
      checkColor(`colors["${key}"]`, value);
    }
    if (!theme.colors['editor.background']) {
      fail('theme: colors["editor.background"] is required');
    }
    if (!theme.colors['editor.foreground']) {
      fail('theme: colors["editor.foreground"] is required');
    }
  }

  if (!Array.isArray(theme.tokenColors)) {
    fail('theme: "tokenColors" must be an array');
  } else {
    const seenSelectors = new Map();
    theme.tokenColors.forEach((rule, index) => {
      const where = `tokenColors[${index}]${rule.name ? ` (${rule.name})` : ''}`;
      if (rule.scope === undefined) {
        fail(`${where}: missing "scope"`);
        return;
      }
      if (!rule.settings || typeof rule.settings !== 'object') {
        fail(`${where}: missing "settings"`);
      } else {
        if ('foreground' in rule.settings) {
          checkColor(`${where}.settings.foreground`, rule.settings.foreground);
        }
        if ('background' in rule.settings) {
          checkColor(`${where}.settings.background`, rule.settings.background);
        }
        if (!('foreground' in rule.settings) && !('fontStyle' in rule.settings)) {
          warn(`${where}: rule has neither foreground nor fontStyle`);
        }
      }
      for (const selector of splitSelectors(rule.scope)) {
        if (seenSelectors.has(selector)) {
          warn(`${where}: duplicate scope selector "${selector}" (first defined at tokenColors[${seenSelectors.get(selector)}])`);
        } else {
          seenSelectors.set(selector, index);
        }
      }
    });
  }

  if (theme.semanticTokenColors !== undefined) {
    if (typeof theme.semanticTokenColors !== 'object' || Array.isArray(theme.semanticTokenColors)) {
      fail('theme: "semanticTokenColors" must be an object');
    } else {
      const SELECTOR = /^(?:(?:\*|[A-Za-z][A-Za-z0-9]*)(?:\.[A-Za-z][A-Za-z0-9]*)*)(?::[A-Za-z][A-Za-z0-9]*)?$/;
      for (const [selector, style] of Object.entries(theme.semanticTokenColors)) {
        const where = `semanticTokenColors["${selector}"]`;
        if (!SELECTOR.test(selector)) {
          fail(`${where}: invalid semantic token selector`);
        }
        if (typeof style === 'string') {
          checkColor(where, style, { allowAlpha: false });
        } else if (style && typeof style === 'object') {
          if ('foreground' in style) {
            checkColor(`${where}.foreground`, style.foreground, { allowAlpha: false });
          }
          for (const flag of ['bold', 'italic', 'underline', 'strikethrough']) {
            if (flag in style && typeof style[flag] !== 'boolean') {
              fail(`${where}.${flag}: must be a boolean`);
            }
          }
        } else {
          fail(`${where}: value must be a color string or a style object`);
        }
      }
    }
  }

  // Contrast report (informational; intentionally warn only).
  if (theme.colors?.['editor.background'] && HEX_COLOR.test(theme.colors['editor.background'])) {
    const background = theme.colors['editor.background'];
    const reported = new Set();
    for (const rule of theme.tokenColors ?? []) {
      const foreground = rule.settings?.foreground;
      if (!foreground || !HEX_COLOR.test(foreground) || reported.has(foreground)) continue;
      reported.add(foreground);
      const ratio = contrastRatio(foreground, background);
      if (ratio < 4.5) {
        const label = rule.name ?? rule.scope;
        warn(`low contrast (${ratio.toFixed(2)}:1, WCAG AA needs 4.5:1) for ${label}: ${foreground} on ${background}`);
      }
    }
  }
}

// ---------------------------------------------------------------------------
// Report
// ---------------------------------------------------------------------------
const themeLabel = manifest?.contributes?.themes?.[0]?.label ?? 'theme';
console.log(`Validating ${manifest?.displayName ?? manifest?.name ?? 'extension'} (${themeLabel})`);

if (manifest && theme) {
  console.log(`  workbench colors : ${Object.keys(theme.colors ?? {}).length}`);
  console.log(`  token rules      : ${theme.tokenColors?.length ?? 0}`);
  console.log(`  semantic colors  : ${Object.keys(theme.semanticTokenColors ?? {}).length}`);
}

for (const message of warnings) {
  console.log(`WARN  ${message}`);
}
for (const message of errors) {
  console.error(`ERROR ${message}`);
}

if (errors.length > 0) {
  console.error(`\nValidation failed with ${errors.length} error(s).`);
  process.exit(1);
}
console.log(`\nValidation passed with ${warnings.length} warning(s).`);
