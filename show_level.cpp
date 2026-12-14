// show_level.cpp
//
// This file is part of: Heum v1
//     https://github.com/Daniel-Zaloga5264
//
// Copyright (C) 2020-2021, 2026 Daniel Za³oga
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

void show_level(string (&level)[16][16])
{
	system("cls");
	SetConsoleTextAttribute(hConsole,7);
	cout<<"  "<<abc;
	
	for(i=0; i<16; i++)
	{
		cout<<abc[i]<<"|";
		
		for(j=0; j<16; j++)
		{
			if(level[i][j][0]<'4')
			{
				if(level[i][j][0]=='1')
				{
					switch(level[i][j][1])
					{
						case 'A': { SetConsoleTextAttribute(hConsole,  7); ch='#'; } break;
						case 'B': { SetConsoleTextAttribute(hConsole,  3); ch='#'; } break;
						case 'C': { SetConsoleTextAttribute(hConsole,  8); ch='#'; } break;
						case 'D': { SetConsoleTextAttribute(hConsole,155); ch='E'; } break;
						case 'E': { SetConsoleTextAttribute(hConsole,155); ch='X'; } break;
						case 'F': { SetConsoleTextAttribute(hConsole,  7); ch='H'; } break;
						case 'G': { SetConsoleTextAttribute(hConsole,  0); ch=' '; } break;
						case 'H': { SetConsoleTextAttribute(hConsole,153); ch=' '; } break;
						case 'I': { SetConsoleTextAttribute(hConsole,170); ch=' '; } break;
						case 'J': { SetConsoleTextAttribute(hConsole,204); ch=' '; } break;
						case 'K':
						{
								 if(level[i][j][2]=='1') { SetConsoleTextAttribute(hConsole,119); ch=' '; }
							else if(level[i][j][2]=='2') { SetConsoleTextAttribute(hConsole,  7); ch=178; }
							else						 { SetConsoleTextAttribute(hConsole,  7); ch=177; }
						}
						break;
						case 'L': { SetConsoleTextAttribute(hConsole,136); ch=' '; } break;
						case 'M': { SetConsoleTextAttribute(hConsole, 51); ch=' '; } break;
					}
				}
				else if(level[i][j][0]=='2')
				{
					switch(level[i][j][1])
					{
						case 'A': { SetConsoleTextAttribute(hConsole,  6); ch='@'; } break;
						case 'B':
						{
							SetConsoleTextAttribute(hConsole,8);
							
							if(level[i][j][2]=='1') ch='\\';
							else					ch='/' ;
						}
						break;
						case 'C': { SetConsoleTextAttribute(hConsole, 85); ch=' '; } break;
						case 'D':
						{
							
							if(level[i][j][2]=='1') SetConsoleTextAttribute(hConsole, 11);
							else					SetConsoleTextAttribute(hConsole,191);
							
							ch='C';
						}
					}
				}
				else
				{
					switch(level[i][j][1])
					{
						case 'A':
						{
								 if(level[i][j][2]=='0') SetConsoleTextAttribute(hConsole,232);
							else if(level[i][j][2]=='1') SetConsoleTextAttribute(hConsole,231);
							else						 SetConsoleTextAttribute(hConsole,239);
							
							ch='F';
						}
						break;
						case 'B':
						{
								 if(level[i][j][2]=='0') SetConsoleTextAttribute(hConsole,184);
							else if(level[i][j][2]=='1') SetConsoleTextAttribute(hConsole,183);
							else						 SetConsoleTextAttribute(hConsole,191);
							
							ch='B';
						}
					}
				}
			}
			else if(level[i][j][0]<'9')
			{
				if(level[i][j][0]=='4')
				{
					switch(level[i][j][1])
					{
						case 'A': { SetConsoleTextAttribute(hConsole, 10); ch='J'; } break;
						case 'B': { SetConsoleTextAttribute(hConsole,  8); ch='B'; } break;
						case 'C': { SetConsoleTextAttribute(hConsole, 14); ch=207; } break;
						case 'D':
						{
							SetConsoleTextAttribute(hConsole,  2);
							
							if(level[i][j][2]=='1') ch='S';
							else					ch='s';
						}
						break;
						case 'E': { SetConsoleTextAttribute(hConsole, 14); ch='S'; } break;
						case 'F': { SetConsoleTextAttribute(hConsole, 13); ch='B'; } break;
						case 'G': { SetConsoleTextAttribute(hConsole,  6); ch='H'; } break;
						case 'H': { SetConsoleTextAttribute(hConsole, 11); ch=158; } break;
					}
				}
				else if(level[i][j][0]=='5')
				{
					
					switch(level[i][j][1])
					{
						case 'A': { SetConsoleTextAttribute(hConsole, 58); ch='J'; } break;
						case 'B': { SetConsoleTextAttribute(hConsole, 56); ch='B'; } break;
						case 'C': { SetConsoleTextAttribute(hConsole, 62); ch=207; } break;
						case 'D':
						{
							SetConsoleTextAttribute(hConsole, 50);
							
							if(level[i][j][2]=='1') ch='S';
							else					ch='s';
						}
						break;
						case 'E': { SetConsoleTextAttribute(hConsole, 62); ch='S'; } break;
						case 'F': { SetConsoleTextAttribute(hConsole, 61); ch='B'; } break;
						case 'G': { SetConsoleTextAttribute(hConsole, 54); ch='H'; } break;
						case 'H': { SetConsoleTextAttribute(hConsole, 59); ch=158; } break;
					}
				}
				else if(level[i][j][0]=='6')
				{
					switch(level[i][j][1])
					{
						case 'A': { SetConsoleTextAttribute(hConsole,138); ch='J'; } break;
						case 'B': { SetConsoleTextAttribute(hConsole,135); ch='B'; } break;
						case 'C': { SetConsoleTextAttribute(hConsole,142); ch=207; } break;
						case 'D':
						{
							SetConsoleTextAttribute(hConsole,130);
							
							if(level[i][j][2]=='1') ch='S';
							else					ch='s';
						}
						break;
						case 'E': { SetConsoleTextAttribute(hConsole,142); ch='S'; } break;
						case 'F': { SetConsoleTextAttribute(hConsole,141); ch='B'; } break;
						case 'G': { SetConsoleTextAttribute(hConsole,134); ch='H'; } break;
						case 'H': { SetConsoleTextAttribute(hConsole,139); ch=158; } break;
					}
				}
				else if(level[i][j][0]=='7')
				{
					switch(level[i][j][1])
					{
						case 'A': { SetConsoleTextAttribute(hConsole,154); ch='J'; } break;
						case 'B': { SetConsoleTextAttribute(hConsole,152); ch='B'; } break;
						case 'C': { SetConsoleTextAttribute(hConsole,158); ch=207; } break;
						case 'D':
						{
							SetConsoleTextAttribute(hConsole,146);
							
							if(level[i][j][2]=='1') ch='S';
							else					ch='s';
						}
						break;
						case 'E': { SetConsoleTextAttribute(hConsole,158); ch='S'; } break;
						case 'F': { SetConsoleTextAttribute(hConsole,157); ch='B'; } break;
						case 'G': { SetConsoleTextAttribute(hConsole,150); ch='H'; } break;
						case 'H': { SetConsoleTextAttribute(hConsole,155); ch=158; } break;
					}
				}
				else
				{
					switch(level[i][j][1])
					{
						case 'A': { SetConsoleTextAttribute(hConsole,106); ch='J'; } break;
						case 'B': { SetConsoleTextAttribute(hConsole,104); ch='B'; } break;
						case 'C': { SetConsoleTextAttribute(hConsole,110); ch=207; } break;
						case 'D':
						{
							SetConsoleTextAttribute(hConsole, 98);
							
							if(level[i][j][2]=='1') ch='S';
							else					ch='s';
						}
						break;
						case 'E': { SetConsoleTextAttribute(hConsole,110); ch='S'; } break;
						case 'F': { SetConsoleTextAttribute(hConsole,109); ch='B'; } break;
						case 'G': { SetConsoleTextAttribute(hConsole,103); ch='H'; } break;
						case 'H': { SetConsoleTextAttribute(hConsole,107); ch=158; } break;
					}
				}
			}
			else
			{
				if(level[i][j][0]=='9')
				{
					switch(level[i][j][1])
					{
						case 'C': { SetConsoleTextAttribute(hConsole,126); ch=207; } break;
						case 'F': { SetConsoleTextAttribute(hConsole,125); ch='B'; } break;
						case 'H': { SetConsoleTextAttribute(hConsole,123); ch=158; } break;
					}
				}
				else if(level[i][j][0]=='A')
				{
					switch(level[i][j][1])
					{
						case 'C': { SetConsoleTextAttribute(hConsole, 94); ch=207; } break;
						case 'F': { SetConsoleTextAttribute(hConsole, 93); ch='B'; } break;
						case 'H': { SetConsoleTextAttribute(hConsole, 91); ch=158; } break;
					}
				}
				else if(level[i][j][0]=='B')
				{
					switch(level[i][j][1])
					{
						case 'C': { SetConsoleTextAttribute(hConsole,158); ch=207; } break;
						case 'F': { SetConsoleTextAttribute(hConsole,157); ch='B'; } break;
						case 'H': { SetConsoleTextAttribute(hConsole,155); ch=158; } break;
					}
				}
				else if(level[i][j][0]=='C')
				{
					switch(level[i][j][1])
					{
						case 'C': { SetConsoleTextAttribute(hConsole,174); ch=207; } break;
						case 'F': { SetConsoleTextAttribute(hConsole,173); ch='B'; } break;
						case 'H': { SetConsoleTextAttribute(hConsole,171); ch=158; } break;
					}
				}
				else
				{
					switch(level[i][j][1])
					{
						case 'C': { SetConsoleTextAttribute(hConsole,206); ch=207; } break;
						case 'F': { SetConsoleTextAttribute(hConsole,205); ch='B'; } break;
						case 'H': { SetConsoleTextAttribute(hConsole,203); ch=158; } break;
					}
				}
			}
			cout<<ch;
			SetConsoleTextAttribute(hConsole,7);
		}
		cout<<"\n";
	}
}
