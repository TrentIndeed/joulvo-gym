import json
import sqlite3


class Store:
    def __init__(self, path):
        self.db = sqlite3.connect(path, check_same_thread=False)
        self.db.execute('PRAGMA journal_mode=WAL')
        self.db.execute('CREATE TABLE IF NOT EXISTS sessions (id TEXT PRIMARY KEY, body TEXT NOT NULL)')
        self.db.execute('CREATE TABLE IF NOT EXISTS settings (key TEXT PRIMARY KEY, body TEXT NOT NULL)')
        self.db.commit()

    def save_session(self, session):
        with self.db:
            self.db.execute('INSERT OR IGNORE INTO sessions VALUES (?, ?)', (session['id'], json.dumps(session, allow_nan=False)))

    def history(self):
        return {'sessions': [json.loads(row[0]) for row in self.db.execute('SELECT body FROM sessions ORDER BY rowid DESC LIMIT 1000')]}

    def get_plan(self):
        row = self.db.execute("SELECT body FROM settings WHERE key='plan'").fetchone()
        return json.loads(row[0]) if row else {'exercises': []}

    def set_plan(self, value):
        with self.db:
            self.db.execute("INSERT OR REPLACE INTO settings VALUES ('plan', ?)", (json.dumps(value, allow_nan=False),))

    def get_setting(self, key, default=None):
        row = self.db.execute('SELECT body FROM settings WHERE key=?', (key,)).fetchone()
        return json.loads(row[0]) if row else default

    def set_setting(self, key, value):
        with self.db:
            self.db.execute('INSERT OR REPLACE INTO settings VALUES (?, ?)', (key, json.dumps(value, allow_nan=False)))

    def close(self):
        self.db.close()
