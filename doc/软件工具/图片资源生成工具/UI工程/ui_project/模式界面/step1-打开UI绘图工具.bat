del project\config\ini\project.ini
copy project\config\ini\project_normal.ini.bak project\config\ini\project.ini
del project\"Application Data"\ui-config
copy project\"Application Data"\ui-config_normal.bak project\"Application Data"\ui-config
cd project
start ..\..\..\UITools\ui-tools.exe