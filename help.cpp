// help.cpp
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

void t_c()
{
	for(k=0; k<1; k++)
	{
		for(i=0; i<16; i++)
		{
			for(j=0; j<16; j++)
			{
				level0[i][j]=test_chars[k][i][j];
			}
		}
		show_level(level0);
	}
}

void help()
{
	system("cls");
	
	t_c();
	
	cout<<"\nUse keys WASD or IJKL or 8456 to control character.\nKey 0 it is exit to menu.\n";
	cout<<"\n1. To menu";
	
	for(;;)
	{
		switch(getch())
	    {
	    	case '1':
		    	return;
	    }
	}
}
