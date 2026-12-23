-- bML02076.lua
-- Answer to the first topic in the skill system staff member's menu (bML02075): the two types of skills, combat
-- skills for weapons and MP skills for techniques, and how they grow. Then bML02080 asks whether to return to the
-- explanations or end the talk.
mswk203431 = "TALKFONT02/font00/I<172>"
funcOneMessage(mswk203431)
-- Two pages on the six combat skills and the kinds of weapons each belongs to.
mswk203432 = "TALKFONT02/font00/I<173>"
funcOneMessage(mswk203432)
mswk203433 = "TALKFONT02/font00/I<174>"
funcOneMessage(mswk203433)
-- The three MP skills: attack, recovery and support techniques.
mswk203434 = "TALKFONT02/font00/I<175>"
funcOneMessage(mswk203434)
-- Four pages on Tech Up checks: when they appear, and that each one raises a skill by one point.
mswk203435 = "TALKFONT02/font00/I<176>"
funcOneMessage(mswk203435)
mswk203436 = "TALKFONT02/font00/I<177>"
funcOneMessage(mswk203436)
mswk203437 = "TALKFONT02/font00/I<178>"
funcOneMessage(mswk203437)
mswk203438 = "TALKFONT02/font00/I<179>"
funcOneMessage(mswk203438)
be:DMsetLua("bML02080.lua")
be:DMrun()
