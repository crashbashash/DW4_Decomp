-- gbox12.lua
-- Runs when box group 12 (GBOX-12, one box with something in it) is finished. Sets flag 195, which records this: the
-- stage's start script puts this box out only while the flag is off, so it does not stand there again on the next
-- visit. Where it stands is not known.
be:FLGset(195, 1)
