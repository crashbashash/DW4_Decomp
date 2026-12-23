-- gbox10.lua
-- Runs when box group 10 of the stage, one box with something in it, is finished. Sets flag 167 (box group 10
-- opened): start.lua puts the group up only while the flag is off, so this box does not stand there again on the next
-- visit once opened.
be:FLGset(167, 1)
