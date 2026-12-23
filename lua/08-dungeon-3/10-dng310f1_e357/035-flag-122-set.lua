-- gbox16.lua
-- When box group 16 is finished, sets flag 122 so that this box does not appear again: start.lua puts the group into
-- the stage only while the flag is off. What is in the box is in the stage's generator files.
be:FLGset(122, 1)
