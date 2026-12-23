-- bht_x_020emagc01c.lua
-- Runs when the bullet x_020emagc01c touches somebody: its attack sequence SQ_ATCK calls this with the word BHit. The
-- bullet then goes over to its sequence SQ_BREK. Which enemy fires it is not known.
be:MDLsetSeq("SQ_BREK")
