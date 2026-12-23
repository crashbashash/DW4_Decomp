-- gbox03.lua
-- When box group 3 is finished, sets flag 166 (this box is done). The stage's start script puts the group out only
-- while this flag is off, so the opened box does not stand there again when the players come back.
be:FLGset(166, 1)
