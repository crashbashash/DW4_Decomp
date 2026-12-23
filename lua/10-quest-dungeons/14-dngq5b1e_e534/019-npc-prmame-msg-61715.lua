-- n_prmame_01v.lua
-- Trade talk of the second PrinceMamemon (copy 1) on very hard difficulty, started when a player hits him. He looks
-- for three weapons and one core (armor1) and offers a fixed weapon or, once, a board (armor2) for the first one
-- found. If the player accepts, itemchange173.lua swaps them; with nothing to trade he only talks.
g_SItemDB = 0
funcOpenMessage("talk", "n_prmame", "プリンスマメモン")
-- Wants the Long Sword delta, gives the Meteor Force epsilon. The 0 after IS is player 1: only his folder is
-- searched.
if be:SYSctlDeviceFolder("IS", 0, "weapon", 28, 0, 0) == 1 then
    mswk61715 = "TALKFONT02/font00/I<387>"
    funcOneMessage(mswk61715)
    mswk61716 = "TALKFONT02/font00/I<388>"
    funcOneMessage(mswk61716)
    mswk61717 = "TALKFONT02/font00/I<389>"
    funcOneMessage(mswk61717)
    -- g_SItem... is what the player gives away, g_TItem... what he gets: DB is the table, ID the row in it.
    -- itemchange173.lua reads them.
    g_SItemDB = "weapon"
    g_SItemID = 28
    g_TItemDB = "weapon"
    g_TItemID = 124
-- Wants the Brave Core beta, gives the Infinity epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "armor1", 1, 0, 0) == 1 then
    mswk61718 = "TALKFONT02/font00/I<387>"
    funcOneMessage(mswk61718)
    mswk61719 = "TALKFONT02/font00/I<390>"
    funcOneMessage(mswk61719)
    mswk61720 = "TALKFONT02/font00/I<391>"
    funcOneMessage(mswk61720)
    g_SItemDB = "armor1"
    g_SItemID = 1
    g_TItemDB = "weapon"
    g_TItemID = 249
-- Wants the Dragoon epsilon, gives the Dbl Rapier epsilon.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 74, 0, 0) == 1 then
    mswk61721 = "TALKFONT02/font00/I<387>"
    funcOneMessage(mswk61721)
    mswk61722 = "TALKFONT02/font00/I<392>"
    funcOneMessage(mswk61722)
    mswk61723 = "TALKFONT02/font00/I<393>"
    funcOneMessage(mswk61723)
    g_SItemDB = "weapon"
    g_SItemID = 74
    g_TItemDB = "weapon"
    g_TItemID = 154
-- Wants the Long Sword epsilon, gives the EXP Board gamma.
elseif be:SYSctlDeviceFolder("IS", 0, "weapon", 29, 0, 0) == 1 then
    mswk61724 = "TALKFONT02/font00/I<387>"
    funcOneMessage(mswk61724)
    mswk61725 = "TALKFONT02/font00/I<394>"
    funcOneMessage(mswk61725)
    mswk61726 = "TALKFONT02/font00/I<395>"
    funcOneMessage(mswk61726)
    g_SItemDB = "weapon"
    g_SItemID = 29
    g_TItemDB = "armor2"
    g_TItemID = 32
-- Nothing he wants was found: two pages of talk, then the window closes.
else
    mswk61727 = "TALKFONT02/font00/I<396>"
    funcOneMessage(mswk61727)
    mswk61728 = "TALKFONT02/font00/I<397>"
    funcOneMessage(mswk61728)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
end
-- g_SItemDB is still the 0 from the top when nothing was found; otherwise the player is asked whether to trade.
if g_SItemDB ~= 0 then
    mswk61729 = "TALKFONT02/font01/I<71>"
    mswk61730 = "TALKFONT02/font02/I<72>"
    mswk61731 = "TALKFONT02/font00/I<398>"
    mswk61732 = "TALKFONT02/font00/I<399>"
    funcChoiceMessage(mswk61729, mswk61730)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- First line, he accepts: itemchange173.lua takes the one item, gives the other and sets flag 388 (the middle of
    -- the quest Trader Hall).
    be:DMcase(0)
    funcOneMessage(mswk61731)
    be:DMsetLua("itemchange173.lua")
    -- Second line, he declines: one more page, and nothing is swapped.
    be:DMcase(1)
    funcOneMessage(mswk61732)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
    be:DMswtEnd()
end
be:DMrun()
