-- gene06.lua
-- When enemy group 6 is finished, sets flag 105 (group 6 finished) and does nothing else; no script of this stage
-- asks for it. The group is started when box group 23 is finished.
be:FLGset(105, 1)
