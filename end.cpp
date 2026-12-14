// end.cpp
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

void light()
{
	SetConsoleTextAttribute(hConsole,15);
	
	for(l=0; l<4; l++)
	{
		system("cls");
		
		switch(l)
		{
			case 0:
			{
				ch_c=219;
			}
			break;
			case 1:
			{
				ch_c=178;
			}
			break;
			case 2:
			{
				ch_c=177;
			}
			break;
			case 3:
			{
				ch_c=176;
			}
		}
		
		for(i=0; i<16; i++)
		{
			for(j=0; j<16; j++)
			{
				cout<<ch_c;
			}
			cout<<endl;
		}
		getch();
	}
}
