-- bML02014.lua
-- First of the three explanations by the lobby's HP and MP staff member (n_digilff), chosen in bML02013: seven pages
-- on the disks that recover HP and MP, how to use them and how to sort them. Then bML02017 asks whether to return to
-- the topics.
mswk201981 = "TALKFONT02/font00/I<29>"
funcOneMessage(mswk201981)
mswk201982 = "TALKFONT02/font00/I<30>"
funcOneMessage(mswk201982)
mswk201983 = "TALKFONT02/font00/I<31>"
funcOneMessage(mswk201983)
mswk201984 = "TALKFONT02/font00/I<32>"
mswk204308 = "TALKFONT02/font00/I<33>"
-- How to use a disk, by console. SYSgetTarget is always 1 (PlayStation 2) in this version, so the other text for
-- console 3 never shows. Which console 3 is, is not known.
if be:SYSgetTarget() == 3 then
    funcOneMessage(mswk204308)
else
    funcOneMessage(mswk201984)
end
mswk201985 = "TALKFONT02/font00/I<34>"
funcOneMessage(mswk201985)
mswk201986 = "TALKFONT02/font00/I<35>"
funcOneMessage(mswk201986)
mswk201987 = "TALKFONT02/font00/I<36>"
funcOneMessage(mswk201987)
be:DMsetLua("bML02017.lua")
be:DMrun()
