//#include "DatabaseAccess.h"
//
//int main()
//{
//	DatabaseAccess galleryDB;
//
//	galleryDB.open();
//
//	User u1 = User(1, "u1");
//	User u2 = User(2, "u2");
//	User u3 = User(3, "u3");
//
//	Album a1 = Album(1, "album1");
//	Album a2 = Album(2, "album2");
//	Album a3 = Album(3, "album3");
//
//	Picture pic1 = Picture(1, "pic1", "C:/Users/Cyber_Magshimim/Pictures/Screenshots/ScreenshotPhysicsExperiment.png", "13/02/2023");
//	Picture pic2 = Picture(2, "pic2");
//	Picture pic3 = Picture(3, "pic3");
//	Picture pic4 = Picture(4, "pic4");
//	Picture pic5 = Picture(5, "pic5");
//	Picture pic6 = Picture(6, "pic6");
//
//	try
//	{
//		galleryDB.createUser(u1);
//		galleryDB.createUser(u2);
//		galleryDB.createUser(u3);
//
//		galleryDB.createAlbum(a1);
//		galleryDB.createAlbum(a2);
//		galleryDB.createAlbum(a3);
//
//		galleryDB.addPictureToAlbumByName("album1", pic1);
//		galleryDB.addPictureToAlbumByName("album1", pic2);
//		galleryDB.addPictureToAlbumByName("album2", pic3);
//		galleryDB.addPictureToAlbumByName("album2", pic4);
//		galleryDB.addPictureToAlbumByName("album3", pic5);
//		galleryDB.addPictureToAlbumByName("album3", pic6);
//
//		galleryDB.tagUserInPicture("album1", "pic1", 1);
//		galleryDB.tagUserInPicture("album1", "pic1", 2);
//		galleryDB.tagUserInPicture("album1", "pic2", 1);
//		galleryDB.tagUserInPicture("album1", "pic2", 2);
//		galleryDB.tagUserInPicture("album2", "pic3", 2);
//		galleryDB.tagUserInPicture("album2", "pic3", 3);
//		galleryDB.tagUserInPicture("album2", "pic4", 1);
//		galleryDB.tagUserInPicture("album2", "pic4", 2);
//		galleryDB.tagUserInPicture("album3", "pic5", 1);
//		galleryDB.tagUserInPicture("album3", "pic5", 3);
//		galleryDB.tagUserInPicture("album3", "pic6", 2);
//		galleryDB.tagUserInPicture("album3", "pic6", 1);
//
//		galleryDB.openPicture(1, "mspaint.exe");
//
//		galleryDB.removePictureFromAlbumByName("album3", "pic5");
//		galleryDB.removePictureFromAlbumByName("album3", "pic6");
//
//		galleryDB.deleteAlbum("album3", 3);
//		galleryDB.deleteUser(u3);		
//	}
//
//	catch (std::exception& e)
//	{
//		std::cout << e.what() << std::endl;
//	}
//	
//
//	galleryDB.close();
//	return 0;
//}