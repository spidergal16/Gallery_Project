#include "DatabaseAccess.h"
#include <string>
#include <io.h>
#include "pch.h"
#include <cstring>
#include <filesystem>

// Global static variable for capturing ctrl+c interrupt
static HANDLE hChildProc = NULL;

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

		std::string allSqlStatement = std::string(sqlStatement1) + sqlStatement2 + sqlStatement3 + sqlStatement4;

		char** errMessage = nullptr;
		res = sqlite3_exec(db, allSqlStatement.c_str(), nullptr, nullptr, errMessage);
		if (res != SQLITE_OK)
		{
			return false;
		}
	}

	return true;
}

void DatabaseAccess::close()
{
	sqlite3_close(db);
	db = nullptr;
}

void DatabaseAccess::clear()
{
	const char* sqlStatement1 = "DELETE FROM USERS; DELETE FROM ALBUMS; DELETE FROM PICTURES; DELETE FROM TAGS;";

	char** errMessage = nullptr;
	int res = sqlite3_exec(db, sqlStatement1, nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}
}

const std::list<User> DatabaseAccess::getUsers() const
{
	std::list<User> m_users;

	std::string selectUsersSql = "SELECT * FROM USERS;";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectUsersSql.c_str(), callbackCreateUsers, &m_users, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	return m_users;	
}

const std::list<Picture> DatabaseAccess::getPictures() const
{
	std::list<Picture> m_pictures;

	std::string selectPicSql = "SELECT * FROM PICTURES;";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectPicSql.c_str(), callbackCreatePictures, &m_pictures, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	return m_pictures;
}

int DatabaseAccess::countTagsOfPicture(const Picture& picture) const
{
	int recordsNumber = 0;

	std::string selectTags = "SELECT * FROM TAGS WHERE PICTURE_ID = " + std::to_string(picture.getId()) + ";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectTags.c_str(), countRecords, &recordsNumber, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	return recordsNumber;
}

int DatabaseAccess::getId(void* data, int argc, char** argv, char** azColName)
{
	int i = 0;

	for (i = 0; i < argc; i++)
	{
		if (std::string(azColName[i]) == "ID")
		{
			*(int*)data = atoi(argv[i]);
		}
	}

	return 0;
}

int DatabaseAccess::countRecords(void* data, int argc, char** argv, char** azColName)
{
	(*(int*)data)++;

	return 0;
}

int DatabaseAccess::callbackCreateAlbums(void* data, int argc, char** argv, char** azColName)
{
	int i = 0;

	Album album = Album();

	for (i = 0; i < argc; i++)
	{
		if (std::string(azColName[i]) == "NAME")
		{
			album.setName(std::string(argv[i]));
		}

		else if (std::string(azColName[i]) == "USER_ID")
		{
			album.setOwner(atoi(argv[i]));
		}

		else if (std::string(azColName[i]) == "CREATION_DATE")
		{
			album.setCreationDate(argv[i]);
		}
	}

	((std::list<Album>*)(data))->push_back(album);

	return 0;
}

int DatabaseAccess::callbackCreateUsers(void* data, int argc, char** argv, char** azColName)
{
	int i = 0;

	int id = 0;
	std::string name;

	// Put the fitting values into id and name.
	for (i = 0; i < argc; i++)
	{
		if (std::string(azColName[i]) == "ID")
		{
			id = atoi(argv[i]);
		}

		else if (std::string(azColName[i]) == "NAME")
		{
			name = std::string(argv[i]);
		}		
		
	}

	User user = User(id, name);

	((std::list<User>*)(data))->push_back(user);

	return 0;
}

int DatabaseAccess::callbackCreatePictures(void* data, int argc, char** argv, char** azColName)
{
	int i = 0;

	int id = 0;
	std::string name;
	std::string location;
	std::string date;

	// Fill each field with the values
	for (i = 0; i < argc; i++)
	{
		if (std::string(azColName[i]) == "ID")
		{
			id = atoi(argv[i]);
		}

		else if (std::string(azColName[i]) == "NAME")
		{
			name = std::string(argv[i]);
		}

		else if (std::string(azColName[i]) == "LOCATION")
		{
			location = std::string(argv[i]);
		}

		else if (std::string(azColName[i]) == "CREATION_DATE")
		{
			date = std::string(argv[i]);
		}
	}

	Picture picture = Picture(id, name, location, date);	

	((std::list<Picture>*)(data))->push_back(picture);

	return 0;
}

int DatabaseAccess::callbackGetName(void* data, int argc, char** argv, char** azColName)
{
	int i = 0;

	std::string* resultStr = static_cast<std::string*>(data);

	for (i = 0; i < argc; i++)
	{
		if (std::string(azColName[i]) == "NAME")
		{
			*resultStr = argv[i];						
		}
	}

	return 0;
}

int DatabaseAccess::callbackGetLocation(void* data, int argc, char** argv, char** azColName)
{
	int i = 0;

	std::string* resultStr = static_cast<std::string*>(data);

	for (i = 0; i < argc; i++)
	{
		if (std::string(azColName[i]) == "LOCATION")
		{
			*resultStr = argv[i];
		}
	}

	return 0;
}

BOOL __stdcall DatabaseAccess::catchCrtlCInt(DWORD ctrlType)
{
	if (ctrlType == CTRL_C_EVENT || ctrlType == CTRL_BREAK_EVENT)
	{
		if (hChildProc != NULL)
		{
			TerminateProcess(hChildProc, 1);
			std::cout << "Ctrl+c was pressed, exiting the app..." << std::endl;
		}

		return TRUE;
	}

	return FALSE;
}

std::string DatabaseAccess::getPictureLocation(int picId) const
{
	std::string picLocation;

	std::string selectPic = "SELECT LOCATION FROM PICTURES WHERE ID = " + std::to_string(picId) + ";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectPic.c_str(), callbackGetLocation, &picLocation, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	return picLocation;
}

void DatabaseAccess::changeFileAttributes(const std::string& filePath)
{
	bool fileIsReadOnly = false;
	DWORD currentAttributes = GetFileAttributesA(filePath.c_str());

	if (currentAttributes == INVALID_FILE_ATTRIBUTES)
	{
		throw std::runtime_error("Invalid file attributes!");
	}

	fileIsReadOnly = currentAttributes & FILE_ATTRIBUTE_READONLY;

	if (!fileIsReadOnly)
	{
		DWORD newAttributes = currentAttributes | FILE_ATTRIBUTE_READONLY;

		if (!SetFileAttributesA(filePath.c_str(), newAttributes))
		{
			throw std::runtime_error("Error while setting file attributes!");
		}

		else
		{
			std::cout << "The picture is now readOnly" << std::endl;
		}
	}

	else
	{
		DWORD newAttributes = currentAttributes & (~FILE_ATTRIBUTE_READONLY);

		if (!SetFileAttributesA(filePath.c_str(), newAttributes))
		{
			throw std::runtime_error("Error while setting file attributes!");
		}

		else
		{
			std::cout << "The picture is no longer readOnly" << std::endl;
		}
	}
	
}

void DatabaseAccess::addPictureToAlbumByName(const std::string& albumName, const Picture& picture)
{
	// Get album id
	Album album = openAlbum(albumName);
	int albumId = 0;

	std::string getIdStatement = "SELECT ID FROM ALBUMS WHERE NAME = \"" + albumName + "\";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, getIdStatement.c_str(), getId, &albumId, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	closeAlbum(album);
	
	int picId = picture.getId();
	std::string picName = picture.getName();
	std::string picLocation = picture.getPath();
	std::string picDate = picture.getCreationDate();
	
	
	std::string insertStatement = "INSERT INTO PICTURES (ID, NAME, LOCATION, CREATION_DATE, ALBUM_ID) VALUES (" + std::to_string(picId) + ", \"" + picName + "\", \"" + picLocation + "\", \"" + picDate + "\", " + std::to_string(albumId) + ");";

	errMessage = nullptr;
	res = sqlite3_exec(db, insertStatement.c_str(), nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}
}

void DatabaseAccess::removePictureFromAlbumByName(const std::string& albumName, const std::string& pictureName)
{
	// Get album id
	Album album = openAlbum(albumName);
	int albumId = 0;

	std::string getIdStatement = "SELECT ID FROM ALBUMS WHERE NAME = \"" + albumName + "\";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, getIdStatement.c_str(), getId, &albumId, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	closeAlbum(album);

	// Statement to delete the picture.
	std::string sqlStatement1 = "DELETE FROM PICTURES WHERE NAME = \"" + pictureName + "\" AND ALBUM_ID = " + std::to_string(albumId) + ";";

	errMessage = nullptr;
	res = sqlite3_exec(db, sqlStatement1.c_str(), nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

}

void DatabaseAccess::tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
	int picId = 0;
	int albumId = 0;

	std::string selectAlbumSql = "SELECT ID FROM ALBUMS WHERE NAME = \"" + albumName + "\";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectAlbumSql.c_str(), getId, &albumId, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	std::string selectPicSql = "SELECT ID FROM PICTURES WHERE NAME = \"" + pictureName + "\" AND ALBUM_ID = " + std::to_string(albumId) + ";";
	errMessage = nullptr;
	res = sqlite3_exec(db, selectPicSql.c_str(), getId, &picId, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	// SQL Statement to add a tag
	std::string sqlStatement1 = "INSERT INTO TAGS (PICTURE_ID, USER_ID) VALUES (" + std::to_string(picId) + ", " + std::to_string(userId) + ");";

	errMessage = nullptr;
	res = sqlite3_exec(db, sqlStatement1.c_str(), nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}
}

void DatabaseAccess::untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId)
{
	int picId = 0;
	int albumId = 0;

	if (!doesAlbumExists(albumName, userId))
	{
		throw std::invalid_argument("Album doesn't exist!");
	}

	std::string selectAlbumSql = "SELECT ID FROM ALBUMS WHERE NAME = \"" + albumName + "\";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectAlbumSql.c_str(), getId, &albumId, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	std::string selectPicSql = "SELECT ID FROM PICTURES WHERE NAME = \"" + pictureName + "\" AND ALBUM_ID = " + std::to_string(albumId) + ";";
	errMessage = nullptr;
	res = sqlite3_exec(db, selectPicSql.c_str(), getId, &picId, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	std::string deleteSql = "DELETE FROM TAGS WHERE PICTURE_ID = " + std::to_string(picId) + " AND USER_ID = " + std::to_string(userId) + ";";
	errMessage = nullptr;
	res = sqlite3_exec(db, deleteSql.c_str(), nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}
}

void DatabaseAccess::openPicture(int picId, const std::string& app) const
{
	std::string picPath = getPictureLocation(picId);	

	// Get the directory that the picture is located in.
	int dirEndIndex = picPath.find_last_of('/');
	std::string picDir = picPath.substr(0, dirEndIndex);	

	STARTUPINFOA startupInfo = { sizeof(startupInfo) };
	PROCESS_INFORMATION processInfo = { 0 };

	std::string commandLine = app + " " + picPath;

	// Create a process for the app
	char* charCommandLine = new char[commandLine.length() + 1];
	strcpy_s(charCommandLine, commandLine.length() + 1, commandLine.c_str());	

	std::filesystem::path picFilePath = picPath;

	auto lastModified = std::filesystem::last_write_time(picFilePath);

	if (!CreateProcessA(NULL, charCommandLine, NULL, NULL, FALSE, 0, NULL, picDir.c_str(), &startupInfo, &processInfo))
	{
		// Throw error in case of failure, and delete allocated memory
		delete[] charCommandLine;		
		throw std::runtime_error("Create process failed!");
	}

	// Delete allocated memory
	delete[] charCommandLine;	

	hChildProc = processInfo.hProcess;

	// Set the catch ctrl+c function to active.
	SetConsoleCtrlHandler(catchCrtlCInt, TRUE);

	// Wait for app to close
	WaitForSingleObject(processInfo.hProcess, INFINITE);	

	// Disable the ctrl+c implemented function
	SetConsoleCtrlHandler(catchCrtlCInt, FALSE);
	hChildProc = NULL;

	// Check if the file was modified in the external app.
	auto newModified = std::filesystem::last_write_time(picFilePath);
	if (newModified != lastModified)
	{
		std::cout << "File was modified in the external app." << std::endl;
	}

	// Free the process memory
	CloseHandle(processInfo.hProcess);
	CloseHandle(processInfo.hThread);
}

void DatabaseAccess::changePicturePermission(int picId) const
{
	std::string picPath = getPictureLocation(picId);

	changeFileAttributes(picPath);
}

void DatabaseAccess::printUsers() const
{
	std::list<User> m_users = getUsers();

	// Print the user list
	std::cout << "Users list:" << std::endl;
	std::cout << "-----------" << std::endl;
	for (const auto& user : m_users) 
	{
		std::cout << user << std::endl;
	}
}

void DatabaseAccess::createUser(User& user)
{
	// Statement to add user
	std::string sqlStatement1 = "INSERT INTO USERS (ID, NAME) VALUES (" + std::to_string(user.getId()) + ", \"" + user.getName() + "\");";

	char** errMessage = nullptr;
	int res = sqlite3_exec(db, sqlStatement1.c_str(), nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement!");
	}

}

void DatabaseAccess::deleteUser(const User& user)
{
	if (!doesUserExists(user.getId()))
	{
		throw std::invalid_argument("User doesn't exist!");
	}

	cleanUserData(user);

	// Statement to delete user.
	std::string sqlStatement1 = "DELETE FROM USERS WHERE ID = " + std::to_string(user.getId()) + ";";

	char** errMessage = nullptr;
	int res = sqlite3_exec(db, sqlStatement1.c_str(), nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}
}

void DatabaseAccess::cleanUserData(const User& user)
{
	if (!doesUserExists(user.getId()))
	{
		throw std::invalid_argument("User doesn't exist!");
	}

	// Statement to delete user data.
	std::string sqlStatement1 = "DELETE FROM ALBUMS WHERE USER_ID = " + std::to_string(user.getId()) + ";";
	std::string sqlStatement2 = "DELETE FROM TAGS WHERE USER_ID = " + std::to_string(user.getId()) + ";";

	char** errMessage = nullptr;
	int res = sqlite3_exec(db, sqlStatement1.c_str(), nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	errMessage = nullptr;
	res = sqlite3_exec(db, sqlStatement2.c_str(), nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}
}

bool DatabaseAccess::doesUserExists(int userId) const
{	
	int count = 0;

	std::string sqlStatement = "SELECT * FROM USERS WHERE ID = " + std::to_string(userId) + ";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, sqlStatement.c_str(), countRecords, &count, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	return count > 0;
}

User DatabaseAccess::getUser(int userId) const
{
	std::string userName;	

	std::string selectUser = "SELECT * FROM USERS WHERE ID = " + std::to_string(userId) + ";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectUser.c_str(), callbackGetName, &userName, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	User user = User(userId, userName);

	return user;
}

int DatabaseAccess::countAlbumsOwnedOfUser(const User& user) const
{
	int recordsNumber = 0;

	std::string selectAlbums = "SELECT * FROM ALBUMS WHERE USER_ID = " + std::to_string(user.getId()) + ";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectAlbums.c_str(), countRecords, &recordsNumber, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	return recordsNumber;
}

int DatabaseAccess::countAlbumsTaggedOfUser(const User& user) const
{
	int recordsNumber = 0;

	std::string selectTags = "SELECT * FROM TAGS WHERE USER_ID = " + std::to_string(user.getId()) + ";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectTags.c_str(), countRecords, &recordsNumber, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	return recordsNumber;
}

int DatabaseAccess::countTagsOfUser(const User& user) const
{
	int recordsNumber = 0;

	std::string selectTags = "SELECT * FROM TAGS WHERE USER_ID = " + std::to_string(user.getId()) + ";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectTags.c_str(), countRecords, &recordsNumber, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	return recordsNumber;
}

float DatabaseAccess::averageTagsPerAlbumOfUser(const User& user) const
{
	int albumsTaggedCount = countAlbumsTaggedOfUser(user);

	if (0 == albumsTaggedCount) {
		return 0;
	}

	return static_cast<float>(countTagsOfUser(user)) / albumsTaggedCount;
}

User DatabaseAccess::getTopTaggedUser() const
{
	int mostTags = 0;
	int currentTags = 0;
	
	User mostTagged = User(0, "");
	std::list<User> m_users = getUsers();

	for (auto it = m_users.begin(); it != m_users.end(); ++it)
	{
		currentTags = countTagsOfUser(*it);

		if (currentTags > mostTags)
		{
			mostTagged = User(it->getId(), it->getName());
			mostTags = currentTags;
		}
	}

	return mostTagged;
}

Picture DatabaseAccess::getTopTaggedPicture() const
{
	int mostTags = 0;
	int currentTags = 0;

	Picture mostTagged = Picture(0, "");
	std::list<Picture> m_pictures = getPictures();

	for (auto it = m_pictures.begin(); it != m_pictures.end(); ++it)
	{
		currentTags = countTagsOfPicture(*it);

		if (currentTags > mostTags)
		{
			mostTagged = Picture(it->getId(), it->getName());
			mostTags = currentTags;
		}
	}

	return mostTagged;
}

std::list<Picture> DatabaseAccess::getTaggedPicturesOfUser(const User& user) const
{
	std::list<Picture> m_pictures;

	std::string selectPicSql = "SELECT PICTURE_ID FROM TAGS WHERE USER_ID = " + std::to_string(user.getId()) + ";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectPicSql.c_str(), callbackCreatePictures, &m_pictures, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	for (auto it = m_pictures.begin(); it != m_pictures.end(); ++it)
	{
		std::string picName;

		std::string selectPic = "SELECT * FROM PICTURES WHERE ID = " + std::to_string(it->getId()) + ";";
		errMessage = nullptr;
		res = sqlite3_exec(db, selectPic.c_str(), callbackGetName, &picName, errMessage);
		if (res != SQLITE_OK)
		{
			throw std::runtime_error("Error with SQL statement");
		}

		it->setName(picName);
	}

	return m_pictures;
}

const std::list<Album> DatabaseAccess::getAlbums() const
{
	std::list<Album> m_albums;

	std::string selectPicSql = "SELECT * FROM ALBUMS WHERE ID IS NOT NULL;";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectPicSql.c_str(), callbackCreateAlbums, &m_albums, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}
	
	return m_albums;
}

const std::list<Album> DatabaseAccess::getAlbumsOfUser(const User& user) const
{
	int userId = user.getId();
	std::list<Album> m_albums;

	std::string selectPicSql = "SELECT * FROM ALBUMS WHERE USER_ID = " + std::to_string(userId) + ";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectPicSql.c_str(), callbackCreateAlbums, &m_albums, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	return m_albums;
}

void DatabaseAccess::createAlbum(const Album& album)
{
	std::string albumName = album.getName();
	int userId = album.getOwnerId();
	std::string creationDate = album.getCreationDate();

	// Statement to add album
	std::string sqlStatement1 = "INSERT INTO ALBUMS (NAME, USER_ID, CREATION_DATE) VALUES (\"" + albumName + "\", " + std::to_string(userId) + ", \"" + creationDate + "\");";

	char** errMessage = nullptr;
	int res = sqlite3_exec(db, sqlStatement1.c_str(), nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}
}

void DatabaseAccess::deleteAlbum(const std::string& albumName, int userId)
{
	if (!doesAlbumExists(albumName, userId))
	{
		throw std::invalid_argument("Album doesn't exist!");
	}

	// Statement to delete album.
	std::string sqlStatement1 = "DELETE FROM ALBUMS WHERE NAME = \"" + albumName +  "\" AND USER_ID = " + std::to_string(userId) + ";";

	char** errMessage = nullptr;
	int res = sqlite3_exec(db, sqlStatement1.c_str(), nullptr, nullptr, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}
}

bool DatabaseAccess::doesAlbumExists(const std::string& albumName, int userId) const
{
	int count = 0;

	std::string selectPicSql = "SELECT * FROM ALBUMS WHERE NAME = \"" + albumName + "\" AND USER_ID = " + std::to_string(userId) + ";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, selectPicSql.c_str(), countRecords, &count, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	return count > 0;
}

Album DatabaseAccess::openAlbum(const std::string& albumName) const
{
	std::list<Album> m_albums;	
	int albumId = 0;

	std::string sqlStatement = "SELECT * FROM ALBUMS WHERE NAME = \"" + albumName + "\";";
	char** errMessage = nullptr;
	int res = sqlite3_exec(db, sqlStatement.c_str(), callbackCreateAlbums, &m_albums, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	if (m_albums.empty())
	{
		throw std::invalid_argument("Album doesn't exist!");
	}

	errMessage = nullptr;
	res = sqlite3_exec(db, sqlStatement.c_str(), getId, &albumId, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	std::list<Picture> picturesList;
	std::string sqlStatement2 = "SELECT * FROM PICTURES WHERE ALBUM_ID = " + std::to_string(albumId) + ";";
	errMessage = nullptr;
	res = sqlite3_exec(db, sqlStatement2.c_str(), callbackCreatePictures, &picturesList, errMessage);
	if (res != SQLITE_OK)
	{
		throw std::runtime_error("Error with SQL statement");
	}

	for (auto it = picturesList.begin(); it != picturesList.end(); ++it)
	{
		m_albums.front().addPicture(*it);
	}

	return m_albums.front();
}

void DatabaseAccess::closeAlbum(Album& pAlbum) const
{
	
}

void DatabaseAccess::printAlbums() const
{
	std::list<Album> m_albums = getAlbums();

	if (m_albums.empty()) {
		throw std::runtime_error("There are no existing albums.");
	}
	std::cout << "Album list:" << std::endl;
	std::cout << "-----------" << std::endl;
	for (const Album& album : m_albums) {
		std::cout << std::setw(5) << "* " << album;
	}
}
