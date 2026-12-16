#pragma once

class ContentLibrary
{
public:
	ContentLibrary(const vector<int>& ids);
	int Draw();

private:
	vector<int> m_source;
	vector<int> m_remaining;

};

