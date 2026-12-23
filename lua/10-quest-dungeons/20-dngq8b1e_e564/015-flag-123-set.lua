-- gbox01.lua
-- When box group 1 of this stage is finished, sets flag 123, so that the stage's setup (start.lua) does not put this
-- box out again when the party comes back.
be:FLGset(123, 1)
