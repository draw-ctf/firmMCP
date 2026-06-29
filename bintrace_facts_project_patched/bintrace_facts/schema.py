SCHEMA_SQL = r'''
PRAGMA foreign_keys=OFF;

CREATE TABLE IF NOT EXISTS meta(
  key TEXT PRIMARY KEY,
  value TEXT
);

CREATE TABLE IF NOT EXISTS functions(
  fid INTEGER PRIMARY KEY,         -- start_ea
  start INTEGER NOT NULL,
  end INTEGER NOT NULL,
  name TEXT,
  seg TEXT,
  flags INTEGER
);

CREATE TABLE IF NOT EXISTS imports(
  ea INTEGER PRIMARY KEY,
  name TEXT,
  module TEXT
);

CREATE TABLE IF NOT EXISTS calls(
  caller_fid INTEGER NOT NULL,
  target_fid INTEGER,
  target_name TEXT,
  callsite_ea INTEGER NOT NULL,
  kind TEXT NOT NULL,
  FOREIGN KEY(caller_fid) REFERENCES functions(fid)
);

CREATE INDEX IF NOT EXISTS idx_calls_target_fid ON calls(target_fid);
CREATE INDEX IF NOT EXISTS idx_calls_target_name ON calls(target_name);
CREATE INDEX IF NOT EXISTS idx_calls_caller_fid ON calls(caller_fid);

CREATE TABLE IF NOT EXISTS code_cache(
  fid INTEGER PRIMARY KEY,
  pseudo TEXT,
  asm TEXT,
  updated_at TEXT,
  FOREIGN KEY(fid) REFERENCES functions(fid)
);
'''
