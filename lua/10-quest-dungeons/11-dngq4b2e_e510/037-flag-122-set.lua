-- gene03.lua
-- When enemy group 3 is finished, sets flag 122. From then on pharaoh coffin 0 already stands open when the stage
-- starts, and its area no longer sets it off.
be:FLGset(122, 1)
