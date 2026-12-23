-- gene13.lua
-- When enemy group 13 is finished, sets flag 178 and does nothing else; no script of this stage asks for it. The
-- group comes when box group 22 is finished, and finishing one of the box groups 25 to 28 takes it away.
be:FLGset(178, 1)
