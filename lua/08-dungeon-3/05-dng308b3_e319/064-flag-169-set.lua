-- gbox12.lua
-- Runs when box group 12 of the stage, one box with something in it, is finished. Sets flag 169 (box group 12
-- opened): start.lua puts the group up only while the flag is off, so this box does not stand there again on the next
-- visit once opened.
be:FLGset(169, 1)
