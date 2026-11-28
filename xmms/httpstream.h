/*  XMMS - Cross-platform multimedia player
 *  Copyright (C) 1998-2000  Peter Alm, Mikael Alm, Olle Hallnas, Thomas Nilsson and 4Front Technologies
 *  Copyright (C) 2026 The CGTK authors
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA.
 */

/*
 * HTTP streaming for the input plugins, kept by XMMS itself: one stream
 * at a time, fetched by a thread of its own into a ring buffer the
 * plugin reads from. The settings are shared by every plugin, in the
 * "stream" section of the XMMS configuration.
 */

#ifndef HTTPSTREAM_H
#define HTTPSTREAM_H

#include <gtk/gtk.h>

typedef struct
{
	gint buffer_size;		/* KB */
	gint prebuffer;			/* percent of the buffer */
	gboolean use_proxy;
	gchar *proxy_host;
	gint proxy_port;
	gboolean proxy_use_auth;
	gchar *proxy_user, *proxy_pass;
	gboolean save_stream;
	gchar *save_path;
	gboolean title_streaming;	/* ask for ICY metadata */
} HttpStreamConfig;

typedef struct
{
	/* Appended to the names of saved streams, such as ".ogg". */
	const gchar *save_suffix;
} HttpStreamClient;

extern HttpStreamConfig http_stream_cfg;

/* Read the shared settings. */
void http_stream_config_load(void);

/*
 * A settings page for a plugin's configuration dialog, and the call its
 * OK button makes to keep what was set on that page.
 */
GtkWidget *http_stream_config_page(void);
void http_stream_config_page_apply(GtkWidget *page);

/* Whether name is an http:// or https:// URL. */
gboolean http_stream_is_url(const gchar *name);

/*
 * Start fetching url from byte offset, closing any stream already open.
 * Reads block until the buffer has filled to the prebuffer level. The
 * stream XMMS opened for url to find its plugin is taken over as it is,
 * with nothing read from it yet.
 */
gboolean http_stream_open(const HttpStreamClient *client, const gchar *url,
			  guint64 offset);

/*
 * For XMMS, before it picks a plugin for url: open it, and wait for its
 * server's reply, the end, or give_up() to say TRUE. FALSE if there was
 * no reply.
 */
gboolean http_stream_probe(const gchar *url, gboolean (*give_up)(void));

/*
 * For a plugin's is_our_file(), with the stream open for url: whether
 * its server said what kind of audio it is, and if so whether that is
 * one of types, a NULL-terminated list of media types such as
 * "audio/aacp". With no type, or one that could be anything, the URL
 * is all there is to go by.
 */
gboolean http_stream_type_known(const gchar *url);
gboolean http_stream_type_is(const gchar *url, const gchar *const *types);

/* Read up to length bytes; 0 at the end of the stream or once closed. */
gint http_stream_read(gpointer data, gint length);

void http_stream_close(void);

/*
 * For the stream open, the title the server last sent, or failing that
 * the station's name; for any other url, its file name.
 */
gchar *http_stream_get_title(const gchar *url);

/*
 * For the stream open, the title the server last sent, or NULL. While
 * it plays, XMMS shows this one in place of the plugin's title, and
 * shows each new one as it comes.
 */
gchar *http_stream_server_title(const gchar *url);

#endif
