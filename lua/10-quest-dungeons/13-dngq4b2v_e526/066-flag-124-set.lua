-- gene05.lua
-- When enemy group 5 is finished, sets flag 124, which the area script that starts the group and the stage's start
-- script check, so that a finished group is remembered.
be:FLGset(124, 1)
