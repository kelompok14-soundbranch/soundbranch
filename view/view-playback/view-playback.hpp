#ifndef VIEW_PLAYBACK_HPP
#define VIEW_PLAYBACK_HPP

#include "../../abstract-data-type/list-playback/list-playback.hpp"

void viewMenuPutarMusik(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist);
void viewPutarPlaylist(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist);
void viewPutarArtis(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist);
void viewPutarAlbum(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist);
void viewPutarGenre(const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist);
void viewPutarPlayback(const ListPlayback& listPlayback, const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist);
void viewTampilkanMusikDiputar(Musik* musik, const ListArtis& listArtis, const ListAlbum& listAlbum, const ListGenre& listGenre, const ListPlaylist& listPlaylist);

#endif
