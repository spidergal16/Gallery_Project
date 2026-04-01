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
	const std::list<Album> getAlbums() const override;
	const std::list<Album> getAlbumsOfUser(const User& user) const override;
	void createAlbum(const Album& album) override;
	void deleteAlbum(const std::string& albumName, int userId) override;
	bool doesAlbumExists(const std::string& albumName, int userId) const override;
	Album openAlbum(const std::string& albumName) const override;
	void closeAlbum(Album& pAlbum) const override;
	void printAlbums() const override;

	// picture related
	void addPictureToAlbumByName(const std::string& albumName, const Picture& picture) override;
	void removePictureFromAlbumByName(const std::string& albumName, const std::string& pictureName) override;
	void tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId) override;
	void untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId) override;
	void openPicture(int picId, const std::string& app) const override;
	void changePicturePermission(int picId) const override; // Function that changes the picturese permissions

	// user related
	void printUsers() const override;
	void createUser(User& user) override;
	void deleteUser(const User& user) override;
	bool doesUserExists(int userId) const override;
	User getUser(int userId) const override;

	// user statistics
	int countAlbumsOwnedOfUser(const User& user) const override;
	int countAlbumsTaggedOfUser(const User& user) const override;
	int countTagsOfUser(const User& user) const override;
	float averageTagsPerAlbumOfUser(const User& user) const override;

	// queries
	User getTopTaggedUser() const override;
	Picture getTopTaggedPicture() const override;
	std::list<Picture> getTaggedPicturesOfUser(const User& user) const override;

	bool open() override;
	void close() override;
	void clear() override;

private:
	sqlite3* db;

	const std::list<User> getUsers() const;
	const std::list<Picture> getPictures() const;
	int countTagsOfPicture(const Picture& picture) const;

	// Callback functions
	static int getId(void* data, int argc, char** argv, char** azColName);
	// Callback function that counts the number of records found
	static int countRecords(void* data, int argc, char** argv, char** azColName);
	static int callbackCreateAlbums(void* data, int argc, char** argv, char** azColName);
	static int callbackCreateUsers(void* data, int argc, char** argv, char** azColName);
	static int callbackCreatePictures(void* data, int argc, char** argv, char** azColName);
	static int callbackGetName(void* data, int argc, char** argv, char** azColName);
	static int callbackGetLocation(void* data, int argc, char** argv, char** azColName);

	// Function that catches ctrl+c interrupt
	static BOOL WINAPI catchCrtlCInt(DWORD ctrlType);

	std::string getPictureLocation(int picId) const;

	// Enable/disable readonly file attribute
	static void changeFileAttributes(const std::string& filePath);

	Album createDummyAlbum(const User& user);
	void cleanUserData(const User& user);
};
