-- gbox04.lua
-- When box group 4 is finished, sets flag 167 (this box is done). The stage's start script puts the group out only
-- while this flag is off, so the opened box does not stand there again when the players come back.
be:FLGset(167, 1)
