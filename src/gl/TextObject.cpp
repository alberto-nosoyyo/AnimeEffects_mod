#include "gl/TextObject.h"

namespace gl {

namespace {
quint16 textChecksum(const QByteArray& aBytes) {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return qChecksum(aBytes);
#else
    return qChecksum(aBytes.constData(), static_cast<uint>(aBytes.size()), Qt::ChecksumIso3309);
#endif
}
} // namespace

TextObject::MapKey TextObject::getMapKey(const QString& aText) {
    auto bytes = aText.toUtf8();
    auto crc16 = textChecksum(bytes);
    return MapKey(crc16, aText);
}

TextObject::TextObject(): mText(), mCRC16(), mTexture(), mWorkCache() {}

TextObject::TextObject(const QString& aText): mText(), mCRC16(), mTexture(), mWorkCache() { setText(aText); }

void TextObject::setText(const QString& aText) {
    mText = aText;
    auto bytes = mText.toUtf8();
    mCRC16 = textChecksum(bytes);
}

int TextObject::pixelCount() const { return mTexture.size().width() * mTexture.size().height(); }

} // namespace gl
