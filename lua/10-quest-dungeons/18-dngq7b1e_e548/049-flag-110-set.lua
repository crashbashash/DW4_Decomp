-- gene11.lua
-- When enemy group 11 is finished, sets flag 110 (group 11 finished) and does nothing else; no script of this stage
-- asks for it. Which enemies are in the group is written in the stage's generator files, not in the scripts.
be:FLGset(110, 1)
