-- cha_f_luce2.lua
-- Called by the sequence SQ_EXIT of f_luce2, the second model of the Lucemon fight, which it plays when players have
-- taken all its HP: makes the boss Lucemon himself (f_luce) play SQ_SWITCH3. So the loss of f_luce2 is passed on to
-- the boss. What Lucemon does in SQ_SWITCH3, and what f_luce2 looks like, is not known.
be:sd("MODELCTRL", "f_luce", 0, "SQ_SWITCH3")
