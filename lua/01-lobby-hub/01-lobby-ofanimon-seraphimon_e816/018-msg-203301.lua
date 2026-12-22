-- bML02072.lua
-- Answer to the third topic in the battle system staff member's menu: shows four pages of talk, then goes on to the
-- choice between returning to the topics and ending the talk.
mswk203301 = "TALKFONT02/font00/I<164>"
funcOneMessage(mswk203301)
mswk203302 = "TALKFONT02/font00/I<165>"
funcOneMessage(mswk203302)
mswk203303 = "TALKFONT02/font00/I<166>"
funcOneMessage(mswk203303)
mswk203304 = "TALKFONT02/font00/I<167>"
funcOneMessage(mswk203304)
be:DMsetLua("bML02073.lua")
be:DMrun()
