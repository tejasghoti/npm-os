#!/usr/bin/env node

// ==========================================
//  VEDES CLI Tool
//  Author: Tejas Ghoti
//  Description: Simple example CLI tool
// ==========================================

const args = process.argv.slice(2);

// Simple argument parser
function parseArgs(args) {
  const res = {};
  for (let i = 0; i < args.length; i++) {
    const a = args[i];
    if (a === '--name' || a === '-n') {
      res.name = args[i + 1];
      i++;
    } else if (a === '--help' || a === '-h') {
      res.help = true;
    } else {
      res._ = res._ || [];
      res._.push(a);
    }
  }
  return res;
}

const options = parseArgs(args);

if (options.help) {
  console.log(`
Usage: vedes [options]

Options:
  -n, --name   Provide your name
  -h, --help   Show this help menu

Examples:
  vedes --name Tejas
  vedes
`);
  process.exit(0);
}

// Main Logic
const user = options.name || "friend";
console.log(`👋 Hello, ${user}! Welcome to VEDES CLI 🚀`);
