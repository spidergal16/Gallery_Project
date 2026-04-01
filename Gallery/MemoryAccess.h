#pragma once
#include <list>
#include "Album.h"
#include "User.h"
#include "IDataAccess.h"

class MemoryAccess : public IDataAccess
{

public:
	MemoryAccess() = default;
	virtual ~MemoryAccess() = default;

	// album related
	const std::list<Album> getAlbums() const override;
	const std::list<Album> getAlbumsOfUser(const User& user) const override;
	void createAlbum(const Album& album) override;
	void deleteAlbum(const std::string& albumName, int userId) override;
	bool doesAlbumExists(const std::string& albumName, int userId) const override;
	Album openAlbum(const std::string& albumName) const override;
	void closeAlbum(Album &pAlbum) const override;
	void printAlbums() const override;

	// picture related
	void addPictureToAlbumByName(const std::string& albumName, const Picture& picture) override;
	void removePictureFromAlbumByName(const std::string& albumName, const std::string& pictureName) override;
	void tagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId) override;
	void untagUserInPicture(const std::string& albumName, const std::string& pictureName, int userId) override;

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
	void close() override {};
	void clear() override;

private:
	std::list<Album> m_albums;
	std::list<User> m_users;

	auto getAlbumIfExists(const std::string& albumName);

	Album createDummyAlbum(const User& user);
	void cleanUserData(const User& user);// Clean user data
};
