#pragma once
#include <list>
#include "sqlite3.h"
#include "Album.h"
#include "User.h"
#include "IDataAccess.h"

class DatabaseAccess : public IDataAccess
{

public:
	DatabaseAccess() = default;
	virtual ~DatabaseAccess() = default;	

	// album related
	const std::list<Album> getAlbums() override;
	const std::list<Album> getAlbumsOfUser(const User& user) override;
	void createAlbum(const Album& album) override;
	void deleteAlbum(const std::string& albumName, int userId) override;
	bool doesAlbumExists(const std::string& albumName, int userId) override;
	Album openAlbum(const std::string& albumName) override;
	void closeAlbum(Album& pAlbum) override;
	void printAlbums() override;

	// picture related
	void addPictureToAlbumByName(const std::string& albumName, const Picture& picture) override;
	void removePictureFromAlbumByName(const std::string& albumName, const std::string& pictureName) override;
	void tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId) override;
	void untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId) override;

	// user related
	void printUsers() override;
	void createUser(User& user) override;
	void deleteUser(const User& user) override;
	bool doesUserExists(int userId) override;
	User getUser(int userId) override;

	// user statistics
	int countAlbumsOwnedOfUser(const User& user) override;
	int countAlbumsTaggedOfUser(const User& user) override;
	int countTagsOfUser(const User& user) override;
	float averageTagsPerAlbumOfUser(const User& user) override;

	// queries
	User getTopTaggedUser() override;
	Picture getTopTaggedPicture() override;
	//std::list<Picture> getTaggedPicturesOfUser(const User& user) override;

	bool open() override;
	void close() override ;
	void clear() override;

private:
	sqlite3* db;

	const std::list<User> getUsers();
	const std::list<Picture> getPictures();
	int countTagsOfPicture(const Picture& picture);

	// Callback functions
	static int getId(void* data, int argc, char** argv, char** azColName);
	// Callback function that counts the number of records found
	static int countRecords(void* data, int argc, char** argv, char** azColName);
	static int callbackCreateAlbums(void* data, int argc, char** argv, char** azColName);
	static int callbackCreateUsers(void* data, int argc, char** argv, char** azColName);
	static int callbackCreatePictures(void* data, int argc, char** argv, char** azColName);
	static int callbackGetName(void* data, int argc, char** argv, char** azColName);

	Album createDummyAlbum(const User& user);
	//void cleanUserData(const User& userId);
};
