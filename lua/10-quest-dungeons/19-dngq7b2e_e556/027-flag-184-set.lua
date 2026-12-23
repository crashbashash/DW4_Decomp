-- gene19.lua
-- When enemy group 19 is finished, sets flag 184 and does nothing else: no door opens, and no script of this stage
-- asks for the flag. Finishing box group 25 stops this enemy group.
be:FLGset(184, 1)
