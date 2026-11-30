"""Additive durable training records; callers hold Service.lock."""
import json
import math


def encode(value):
    return json.dumps(value, allow_nan=False, separators=(',', ':'))


class TrainingStore:
    def __init__(self, db):
        self.db = db
        with db:
            db.execute('CREATE TABLE IF NOT EXISTS training_settings (key TEXT PRIMARY KEY, body TEXT NOT NULL)')
            db.execute('CREATE TABLE IF NOT EXISTS training_sets (id TEXT PRIMARY KEY, body TEXT NOT NULL)')
            db.execute('CREATE TABLE IF NOT EXISTS training_samples (set_id TEXT, seq INTEGER, body TEXT NOT NULL, PRIMARY KEY(set_id,seq))')
            db.execute('CREATE TABLE IF NOT EXISTS training_reps (set_id TEXT, seq INTEGER, body TEXT NOT NULL, PRIMARY KEY(set_id,seq))')

    def get(self, key, default):
        row = self.db.execute('SELECT body FROM training_settings WHERE key=?', (key,)).fetchone()
        return json.loads(row[0]) if row else default

    def put(self, key, value):
        with self.db:
            self.db.execute('INSERT OR REPLACE INTO training_settings VALUES (?,?)', (key, encode(value)))

    def save(self, record, sample=None, rep=None):
        with self.db:
            self.db.execute('INSERT OR REPLACE INTO training_sets VALUES (?,?)', (record['id'], encode(record)))
            if sample:
                self.db.execute('INSERT OR IGNORE INTO training_samples VALUES (?,?,?)', (record['id'], sample['seq'], encode(sample)))
            if rep:
                self.db.execute('INSERT OR IGNORE INTO training_reps VALUES (?,?,?)', (record['id'], rep['seq'], encode(rep)))

    def history(self):
        return [json.loads(row[0]) for row in self.db.execute('SELECT body FROM training_sets ORDER BY rowid DESC LIMIT 1000')]

    def sample_count(self):
        return self.db.execute('SELECT COUNT(*) FROM training_samples').fetchone()[0]

    def detail(self, ident):
        row = self.db.execute('SELECT body FROM training_sets WHERE id=?', (ident,)).fetchone()
        if not row:
            return None
        record = json.loads(row[0])
        count=self.db.execute('SELECT COUNT(*) FROM training_samples WHERE set_id=?',(ident,)).fetchone()[0]
        stride=max(1,math.ceil(count/5000))
        record['totalSamples']=count;record['sampleStride']=stride
        record['samples'] = [json.loads(x[0]) for x in self.db.execute(
            'SELECT body FROM training_samples WHERE set_id=? AND ((seq-1)%?=0 OR seq=(SELECT MAX(seq) FROM training_samples WHERE set_id=?)) ORDER BY seq',
            (ident,stride,ident))]
        record['repRecords'] = [json.loads(x[0]) for x in self.db.execute('SELECT body FROM training_reps WHERE set_id=? ORDER BY seq', (ident,))]
        return record

    def samples(self,ident):
        for row in self.db.execute('SELECT body FROM training_samples WHERE set_id=? ORDER BY seq',(ident,)):
            yield json.loads(row[0])

    def delete(self, ident):
        with self.db:
            for table in ['training_samples', 'training_reps']:
                self.db.execute(f'DELETE FROM {table} WHERE set_id=?', (ident,))
            self.db.execute('DELETE FROM training_sets WHERE id=?', (ident,))
