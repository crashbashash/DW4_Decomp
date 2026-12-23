-- gbox02.lua
-- When box group 2 of this stage is finished, sets flag 124, so that the stage's setup (start.lua) does not put this
-- box out again when the party comes back.
be:FLGset(124, 1)
