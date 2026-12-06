// SPDX-License-Identifier: GPL-2.0-or-later

#include "perfoutputwidgettext.h"

#include <QScrollBar>
#include <QTest>
#include <QTextEdit>

class TestPerfOutputWidgetText : public QObject
{
    Q_OBJECT

private slots:
    void testOutputScrolling()
    {
        PerfOutputWidgetText widget;
        widget.resize(300, 200);
        widget.show();

        const auto textEdit = widget.findChild<QTextEdit*>();
        QVERIFY(textEdit);
        const auto scrollbar = textEdit->verticalScrollBar();
        const auto output = QStringLiteral("record output\n").repeated(40);

        widget.addOutput(output);
        QTRY_VERIFY(scrollbar->maximum() > 0);
        QCOMPARE(scrollbar->value(), scrollbar->maximum());

        scrollbar->setValue(scrollbar->maximum() / 2);
        const auto previousPosition = scrollbar->value();
        auto previousMaximum = scrollbar->maximum();
        widget.addOutput(output);
        QTRY_VERIFY(scrollbar->maximum() > previousMaximum);
        QCOMPARE(scrollbar->value(), previousPosition);

        scrollbar->setValue(scrollbar->maximum());
        previousMaximum = scrollbar->maximum();
        widget.addOutput(output);
        QTRY_VERIFY(scrollbar->maximum() > previousMaximum);
        QCOMPARE(scrollbar->value(), scrollbar->maximum());
    }
};

QTEST_MAIN(TestPerfOutputWidgetText)

#include "tst_perfoutputwidgettext.moc"
