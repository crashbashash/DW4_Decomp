-- n_digilff_08.lua
-- Talk with the lobby's Digi-Elf who is the staff member for equipment: shows her greeting, then the scene goes on
-- with the script bML02054.lua.
if 1 == 1 then
    if 1 == 1 then
        funcOpenMessage("talk", "n_digilff", "そうびスタッフ")
        mswk10056 = "TALKFONT02/font00/I<407>"
        funcOneMessage(mswk10056)
        be:DMsetLua("bML02054.lua")
        be:DMrun()
    else
        be:MsgBox("デバッグ：会話の制御に抜けがあります")
    end
end
