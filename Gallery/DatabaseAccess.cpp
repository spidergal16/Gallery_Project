#include "DatabaseAccess.h"

#include <string>
#include <io.h>

bool DatabaseAccess::open()
{	
	std::string dbFileName = "GalleryDB.sqlite";
	int fileExist = _access(dbFileName.c_str(), 0);
	int res = sqlite3_open(dbFileName.c_str(), &db);
	if (res != SQLITE_OK) 
	{
		db = nullptr;		
		std::cout << "Failed to open DB" << std::endl;
		return false;
	}

	if (fileExist != 0) 
	{
		// Create the 4 tables
		const char* sqlStatement1 = "CREATE TABLE USERS (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, NAME TEXT NOT NULL);";
		const char* sqlStatement2 = "CREATE TABLE ALBUMS (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, NAME TEXT NOT NULL, CREATION_DATE TEXT NOT NULL, USER_ID INTEGER NOT NULL);";
		const char* sqlStatement3 = "CREATE TABLE PICTURES (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, NAME TEXT NOT NULL, LOCATION TEXT NOT NULL, CREATION_DATE TEXT NOT NULL, ALBUM_ID INTEGER NOT NULL);";
		const char* sqlStatement4 = "CREATE TABLE TAGS (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, PICTURE_ID INTEGER NOT NULL, USER_ID INTEGER NOT NULL);";

		char** errMessage = nullptr;
		res = sqlite3_exec(db, sqlStatement1, nullptr, nullptr, errMessage);
		if (res != SQLITE_OK)
		{
			return false;
		}
			
		res = sqlite3_exec(db, sqlStatement2, nullptr, nullptr, errMessage);
		if (res != SQLITE_OK)
		{
			return false;
		}

		res = sqlite3_exec(db, sqlStatement3, nullptr, nullptr, errMessage);
		if (res != SQLITE_OK)
		{
			return false;
		}

		res = sqlite3_exec(db, sqlStatement4, nullptr, nullptr, errMessage);
		if (res != SQLITE_OK)
		{
			return false;
		}
	}
}

void DatabaseAccess::close()
{
	sqlite3_close(db);
	db = nullptr;
}

void DatabaseAccess::clear()
{
	m_users.clear();
	m_albums.clear();
}

void DatabaseAccess::tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
	auto result = getAlbumIfExists(albumName);

	(*result).tagUserInPicture(userId, pictureName);

	Picture pic = (*result).getPicture(pictureName);
	int picId = pic.getId();

	// SQL Statement to add a tag
	std::string sqlStatement1 = "INSERT INTO TAGS (PICTURE_ID, USER_ID) VALUES (" + std::to_string(picId) + ", " + std::to_string(userId) + ");";

	char** errMessage = nullptr;
	int res = sqlite3_exec(db, sqlStatement1.c_str(), nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::exception("Error with SQL statement");
	}
}

void DatabaseAccess::createUser(User& user)
{
	m_users.push_back(user);

	// Statement to add user
	std::string sqlStatement1 = "INSERT INTO USERS VALUES (" + std::to_string(user.getId()) + user.getName() + ");";

	char** errMessage = nullptr;
	int res = sqlite3_exec(db, sqlStatement1.c_str(), nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::exception("Error with SQL statement");
	}

}

void DatabaseAccess::deleteUser(const User& user)
{
	if (doesUserExists(user.getId())) 
	{
		// Delete user from the user list.
		for (auto iter = m_users.begin(); iter != m_users.end(); ++iter) 
		{
			if (*iter == user) {
				iter = m_users.erase(iter);
				return;
			}
		}

		// Statement to delete user.
		std::string sqlStatement1 = "DELETE FROM USERS WHERE ID = " + std::to_string(user.getId()) + ";";
		
		char** errMessage = nullptr;
		int res = sqlite3_exec(db, sqlStatement1.c_str(), nullptr, nullptr, errMessage);
		if (res != SQLITE_OK)
		{
			throw std::exception("Error with SQL statement");
		}
	}
}

void DatabaseAccess::untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
	auto result = getAlbumIfExists(albumName);

	(*result).untagUserInPicture(userId, pictureName);

	Picture pic = (*result).getPicture(pictureName);
	int picId = pic.getId();

	// SQL Statement to delete the tag.
	std::string sqlStatement1 = "DELETE FROM TAGS WHERE PICTURE_ID = " + std::to_string(picId) + " AND USER_ID = " + std::to_string(userId) + ";";

	// Send the SQL statement.
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, sqlStatement1.c_str(), nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::exception("Error with SQL statement");
	}
}
