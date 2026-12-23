-- n_prmame_01v.lua
-- Trade talk of the second PrinceMamemon (copy 1) on very hard difficulty, started by hit_n_prmame.lua when a player
-- speaks to him. He offers a fixed weapon or board for the first of three weapons and one core that player 1 carries.
-- If the player accepts, itemchange173.lua carries out the trade; with nothing to trade he only says good-bye.

-- 0 means nothing to trade was found. Below, g_SItemDB and g_SItemID are the table and row of the item he wants,
-- g_TItemDB and g_TItemID of the one he gives.
g_SItemDB = 0
funcOpenMessage("talk", "n_prmame", "プリンスマメモン")
-- Only player 1's folder is searched, and only the first match counts. Wants Long Sword delta, gives Meteor Force
-- epsilon.
if be:SYSctlDeviceFolder("IS", 0, "weapon", 28, 0, 0) == 1 then
    mswk61715 = "TALKFONT02/font00/I<387>"
    funcOneMessage(mswk61715)
    mswk61716 = "TALKFONT02/font00/I<388>"
    funcOneMessage(mswk61716)
    mswk61717 = "TALKFONT02/font00/I<389>"
    funcOneMessage(mswk61717)
    g_SItemDB = "weapon"
    g_SItemID = 28
    g_TItemDB = "weapon"
    g_TItemID = 124
-- Wants Brave Core beta (armor1 holds the cores), gives Infinity epsilon.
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
-- Wants Dragoon epsilon, gives Dbl Rapier epsilon.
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
-- Wants Long Sword epsilon, gives EXP Board gamma (armor2 holds the boards).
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
-- Player 1 has none of the four: a greeting and a good-bye, no offer.
else
    mswk61727 = "TALKFONT02/font00/I<396>"
    funcOneMessage(mswk61727)
    mswk61728 = "TALKFONT02/font00/I<397>"
    funcOneMessage(mswk61728)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
end
-- Something was found: the player may accept or refuse the trade.
if g_SItemDB ~= 0 then
    mswk61729 = "TALKFONT02/font01/I<71>"
    mswk61730 = "TALKFONT02/font02/I<72>"
    mswk61731 = "TALKFONT02/font00/I<398>"
    mswk61732 = "TALKFONT02/font00/I<399>"
    funcChoiceMessage(mswk61729, mswk61730)
    be:DMswtSD("SELECTCTRL", "i_messcr", g_messPlayerNo, "GETSELECT")
    -- Accepted: he thanks, then itemchange173.lua takes the wanted item, gives the offered one and sets flag 388 (the
    -- middle of the quest Trader Hall).
    be:DMcase(0)
    funcOneMessage(mswk61731)
    be:DMsetLua("itemchange173.lua")
    -- Refused: he is sorry about it and the talk ends; nothing changes hands.
    be:DMcase(1)
    funcOneMessage(mswk61732)
    funcCloseMessage("talk", "n_prmame", "プリンスマメモン")
    be:DMswtEnd()
end
be:DMrun()
