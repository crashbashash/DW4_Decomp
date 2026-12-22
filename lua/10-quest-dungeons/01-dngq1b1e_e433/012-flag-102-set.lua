-- gene03.lua
-- When enemy group 3 is finished, sets flag 102, which keeps the group from being started again. The stage's start
-- clears the flag as long as enemy group 4 has not been finished (flag 103).
be:FLGset(102, 1)
