#ifndef UTIL_TEXTUTIL_H
#define UTIL_TEXTUTIL_H

#include <QtGlobal>

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QtCore5Compat/QTextCodec>
#include <QtCore5Compat/QTextDecoder>
#else
#include <QTextCodec>
#endif
#include <QStringList>

namespace util {

class TextUtil {
public:
    class ShiftJisDecoder {
    public:
        ShiftJisDecoder();
        ~ShiftJisDecoder();
        QString decode(const char* aText) const;

    private:
        QTextCodec* mCodec;
        QTextDecoder* mDecoder;
    };

    static float getShiftJisScore(const char* aStr, size_t aSize);

    static QStringList splitAndTrim(const QString& aText, QChar aSplit);

private:
    TextUtil() {}
};

} // namespace util

#endif // UTIL_TEXTUTIL_H
