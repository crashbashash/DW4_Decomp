-- gene14.lua
-- When enemy group 14 is finished, sets flag 179 and does nothing else; no script of this stage asks for it. The
-- group comes when box group 23 is finished, and finishing one of the box groups 25 to 28 takes it away.
be:FLGset(179, 1)
