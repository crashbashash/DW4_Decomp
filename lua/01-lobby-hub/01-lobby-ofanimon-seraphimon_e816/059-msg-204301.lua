-- bML02113.lua
-- Answer to the third topic in the armor board staff member's menu (bML02111): seven pages on the colors of armor
-- board names, which show how much the values of a board are raised. Then bML02100 asks whether to go back into the
-- talk or end it.
mswk204301 = "TALKFONT02/font00/I<253>"
funcOneMessage(mswk204301)
mswk204302 = "TALKFONT02/font00/I<254>"
funcOneMessage(mswk204302)
-- Two pages on what is raised: defense on one kind of board, on the other a value that depends on the board type.
mswk204303 = "TALKFONT02/font00/I<255>"
funcOneMessage(mswk204303)
mswk204304 = "TALKFONT02/font00/I<256>"
funcOneMessage(mswk204304)
-- Two pages on which color stands for which range of bonus.
mswk204305 = "TALKFONT02/font00/I<257>"
funcOneMessage(mswk204305)
-- This page and the next are the same texts as the last two in the weapon unit talk (bML02110).
mswk204306 = "TALKFONT02/font00/I<247>"
funcOneMessage(mswk204306)
mswk204307 = "TALKFONT02/font00/I<248>"
funcOneMessage(mswk204307)
be:DMsetLua("bML02100.lua")
be:DMrun()
