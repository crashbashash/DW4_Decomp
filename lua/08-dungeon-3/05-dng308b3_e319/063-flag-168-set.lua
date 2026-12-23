-- gbox11.lua
-- Runs when box group 11 of the stage, one box with something in it, is finished. Sets flag 168 (box group 11
-- opened): start.lua puts the group up only while the flag is off, so this box does not stand there again on the next
-- visit once opened.
be:FLGset(168, 1)
