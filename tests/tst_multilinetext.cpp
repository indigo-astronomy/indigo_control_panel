// Copyright (c) 2026 Rumen G.Bogdanovski
// All rights reserved.
//
// You can use this software under the terms of 'INDIGO Astronomy
// open-source license' (see LICENSE.md).
//
// THIS SOFTWARE IS PROVIDED BY THE AUTHORS 'AS IS' AND ANY EXPRESS
// OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
// WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
// ARE DISCLAIMED. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY
// DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
// DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE
// GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
// WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
// NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
// SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

//  Tests for multilinetext.cpp - which text items get the multi-line editor.

#include <QtTest>
#include <indigo/indigo_bus.h>
#include <indigo/indigo_names.h>
#include "multilinetext.h"

static bool multiline(const char *property_name, const char *item_name) {
	indigo_property *p = indigo_init_text_property(nullptr, "Dev", property_name, "Group", "Label", INDIGO_OK_STATE, INDIGO_RW_PERM, 1);
	indigo_init_text_item(p->items, item_name, item_name, "");
	bool result = is_multiline_text_item(p, p->items);
	indigo_release_property(p);
	return result;
}

class TestMultilineText : public QObject {
	Q_OBJECT

private slots:
	void script_items();
	void task_items();
	void scheduler_history();
	void scheduler_plan();
	void scheduler_timeline();
	void scheduler_table_headers();
	void entries_item_of_other_property();
	void other_items_of_history_property();
	void ordinary_text_items();
};

void TestMultilineText::script_items() {
	QVERIFY(multiline("AGENT_SCRIPTING_ADD_SCRIPT", "SCRIPT"));
	QVERIFY(multiline("AGENT_SCRIPTING_SCRIPT_0", "SCRIPT"));
}

void TestMultilineText::task_items() {
	QVERIFY(multiline("AGENT_SCHEDULER_TASK_0", "TASK"));
}

void TestMultilineText::scheduler_history() {
	QVERIFY(multiline(AGENT_SCHEDULER_HISTORY_PROPERTY_NAME, AGENT_SCHEDULER_HISTORY_ENTRIES_ITEM_NAME));
}

void TestMultilineText::scheduler_plan() {
	QVERIFY(multiline(AGENT_SCHEDULER_PLAN_PROPERTY_NAME, AGENT_SCHEDULER_PLAN_ENTRIES_ITEM_NAME));
}

void TestMultilineText::scheduler_timeline() {
	QVERIFY(multiline(AGENT_SCHEDULER_TIMELINE_PROPERTY_NAME, AGENT_SCHEDULER_TIMELINE_ENTRIES_ITEM_NAME));
}

void TestMultilineText::scheduler_table_headers() {
	//  the header and the night of a table are one line
	QVERIFY(!multiline(AGENT_SCHEDULER_HISTORY_PROPERTY_NAME, AGENT_SCHEDULER_HISTORY_HEADER_ITEM_NAME));
	QVERIFY(!multiline(AGENT_SCHEDULER_PLAN_PROPERTY_NAME, AGENT_SCHEDULER_PLAN_HEADER_ITEM_NAME));
	QVERIFY(!multiline(AGENT_SCHEDULER_PLAN_PROPERTY_NAME, AGENT_SCHEDULER_PLAN_NIGHT_ITEM_NAME));
	QVERIFY(!multiline(AGENT_SCHEDULER_TIMELINE_PROPERTY_NAME, AGENT_SCHEDULER_TIMELINE_HEADER_ITEM_NAME));
}

void TestMultilineText::entries_item_of_other_property() {
	//  "ENTRIES" is a generic name - only the scheduler table items qualify
	QVERIFY(!multiline("SOME_OTHER_PROPERTY", "ENTRIES"));
}

void TestMultilineText::other_items_of_history_property() {
	QVERIFY(!multiline(AGENT_SCHEDULER_HISTORY_PROPERTY_NAME, "NAME"));
	QVERIFY(!multiline(AGENT_SCHEDULER_PLAN_PROPERTY_NAME, "NAME"));
}

void TestMultilineText::ordinary_text_items() {
	QVERIFY(!multiline("FILE_NAME", "PATH"));
	QVERIFY(!multiline("AGENT_SCRIPTING_ADD_SCRIPT", "NAME"));
	//  Prefix matches do not count
	QVERIFY(!multiline("PROP", "SCRIPTS"));
	QVERIFY(!multiline("PROP", "TASK_LIST"));
}

QTEST_APPLESS_MAIN(TestMultilineText)
#include "tst_multilinetext.moc"
