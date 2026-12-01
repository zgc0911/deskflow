/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2025 Chris Rizzitello <sithlord48@gmail.com>
 * SPDX-FileCopyrightText: (C) 2014 - 2016 Synergy App Ltd
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "ServerTests.h"

#include "server/Server.h"

void ServerTests::SwitchToComputerInfo_alloc_computer()
{
  auto actual = new Server::SwitchToComputerInfo("test");
  QCOMPARE(actual->m_computer, "test");
  delete actual;
}

void ServerTests::KeyboardBroadcastInfo_alloc_stateAndComputers()
{
  auto info = new Server::KeyboardBroadcastInfo(Server::KeyboardBroadcastInfo::State::kOn, "test");
  QCOMPARE(info->m_state, Server::KeyboardBroadcastInfo::State::kOn);
  QCOMPARE(info->m_computers, "test");
  delete info;
}

void ServerTests::sharesFiles_followsTheOptions()
{
  deskflow::server::Config::ScreenOptions options;
  // the option is not there, as with a configuration from before it existed
  QVERIFY(Server::sharesFiles(options, true, 3072));

  options[kOptionFileSharing] = 1;
  QVERIFY(Server::sharesFiles(options, true, 3072));

  // switched off by the user while the clipboard is still shared
  options[kOptionFileSharing] = 0;
  QVERIFY(!Server::sharesFiles(options, true, 3072));

  // the clipboard is not shared at all
  options[kOptionFileSharing] = 1;
  QVERIFY(!Server::sharesFiles(options, false, 3072));
  QVERIFY(!Server::sharesFiles(options, true, 0));
}

QTEST_MAIN(ServerTests)
