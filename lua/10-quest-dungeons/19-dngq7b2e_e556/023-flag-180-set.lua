-- gene15.lua
-- When enemy group 15 is finished, sets flag 180 and does nothing else; no script of this stage asks for it. The
-- group comes when box group 24 is finished, and finishing one of the box groups 25 to 28 takes it away.
be:FLGset(180, 1)
