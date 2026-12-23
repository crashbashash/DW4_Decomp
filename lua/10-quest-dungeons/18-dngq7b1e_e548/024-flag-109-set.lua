-- gene10.lua
-- When enemy group 10 is finished, sets flag 109 (enemy group 10 finished) and does nothing else: no door opens and
-- no other group starts. No script of this stage asks for the flag.
be:FLGset(109, 1)
