local onEvent,draw,tick
local w,h=1920,1080
local calls={}
local vise={log=function(s)assert(not s:find("error"))end,events={on=function(k,f)assert(k=="cyberspeedometer.vehicle.v2");onEvent=f end},
on_tick=function(f)tick=f end,ui={viewport_size=function()return w,h end,on_hud=function(f)draw=f end,draw_image=function(...)table.insert(calls,{...});return true end}}

local status,up="idle",false
vise.gameui={phone={is_open=function()return up end,call_state=function()return {state=status}end}}
