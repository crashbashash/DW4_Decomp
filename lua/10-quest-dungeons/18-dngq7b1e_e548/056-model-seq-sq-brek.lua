-- bht_x_020emagc01c.lua
-- Called by the attack sequence of the bullet or effect x_020emagc01c when it touches somebody (BHit): switches it to
-- its sequence SQ_BREK. Which enemy or attack fires it, what SQ_BREK looks like and why it does not simply vanish
-- like other bullets of this stage is not known from the scripts.
be:MDLsetSeq("SQ_BREK")
