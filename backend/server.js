require('dotenv').config();
const express = require('express');
const { execFile } = require('child_process');
const path = require('path');
const cors = require('cors');

const app = express();
app.use(cors({
  origin: process.env.FRONTEND_URL,
}));

const ENGINE_PATH = path.join(__dirname, './core-engine','engine.exe');

// Which CLI args each model needs, in the exact order main.cpp expects them.
// Each entry is a list of query-param names to pull from req.query, in order.
const MODEL_ARGS = {
  mm1: ['lambda', 'mu'],
  mms: ['lambda', 'mu', 'servers'],
  mg1: ['lambda', 'mu', 'serviceVariance'],
  mgs: ['lambda', 'mu', 'serviceVariance', 'servers'],
  gg1: ['lambda', 'mu', 'arrivalVariance', 'serviceVariance'],
  ggs: ['lambda', 'mu', 'arrivalVariance', 'serviceVariance', 'servers'],
};

const FLOAT_RE = /^-?\d+(\.\d+)?$/;
const INT_RE = /^\d+$/;

// Fields that must be positive integers (currently just server count);
// everything else in MODEL_ARGS is validated as a float.
const INTEGER_FIELDS = new Set(['servers']);

function validateParam(name, value) {
  if (value === undefined || value === null || value === '') {
    return `Missing required parameter: ${name}`;
  }
  if (INTEGER_FIELDS.has(name)) {
    if (!INT_RE.test(value) || parseInt(value, 10) <= 0) {
      return `${name} must be a positive integer`;
    }
  } else {
    if (!FLOAT_RE.test(value) || parseFloat(value) < 0) {
      return `${name} must be a non-negative number`;
    }
  }
  return null;
}

app.get('/api/calculate', (req, res) => {
  const { model } = req.query;

  if (!model || !Object.prototype.hasOwnProperty.call(MODEL_ARGS, model)) {
    return res.status(400).json({ error: `Unknown or missing model: ${model}` });
  }

  const argNames = MODEL_ARGS[model];
  const args = [];

  for (const name of argNames) {
    const value = req.query[name];
    const err = validateParam(name, value);
    if (err) return res.status(400).json({ error: err });
    args.push(value);
  }

  // Extra guard: lambda must be strictly positive (mu too), even though
  // the regex above already rejects negatives — zero rates are meaningless.
  const lambdaIdx = argNames.indexOf('lambda');
  const muIdx = argNames.indexOf('mu');
  if (parseFloat(args[lambdaIdx]) <= 0) {
    return res.status(400).json({ error: 'lambda must be a positive number' });
  }
  if (parseFloat(args[muIdx]) <= 0) {
    return res.status(400).json({ error: 'mu must be a positive number' });
  }

  console.log(`Executing: ${ENGINE_PATH} ${model} ${args.join(' ')}`);

  // execFile (not exec) — args are passed as an array, never interpolated
  // into a shell string, so there is no shell/command-injection risk here.
  execFile(ENGINE_PATH, [model, ...args], (error, stdout, stderr) => {
    if (error || stderr) {
      return res.status(400).json({ error: stderr?.trim() || error?.message || 'Calculation error' });
    }

    const resArray = stdout
      .trim()
      .replace(/\r/g, '')
      .split(',')
      .filter((x) => x !== '');

    res.json({
      trafficIntensity: resArray[0] ?? null,
      avgCustomersSystem: resArray[1] ?? null,
      avgCustomersQueue: resArray[2] ?? null,
      waitTimeSystem: resArray[3] ?? null,
      waitTimeQueue: resArray[4] ?? null,
      probZeroCustomers: resArray[5] ?? null,
    });
  });
});

const PORT = process.env.PORT || 5000;
app.listen(PORT, () => console.log(`Backend live on http://localhost:${PORT}`));