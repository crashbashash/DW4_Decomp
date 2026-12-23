-- bht_x_020emagc01c.lua
-- Runs when x_020emagc01c, a bullet or blow, touches somebody during its sequence SQ_ATCK, and makes it play its
-- breaking sequence, SQ_BREK. Who fires it, and why it breaks where this stage's other bullets just vanish, is not
-- known.
be:MDLsetSeq("SQ_BREK")
