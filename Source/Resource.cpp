////////////////////////////////////////////////////////////////////////////////
#include "Resource.h"

////////////////////////////////////////////////////////////////////////////////
class IconEngine final : public QIconEngine
{
public:
	explicit IconEngine(const QString& name, QColor color = Qt::transparent) :
		name(name),
		color(color)
	{
		if (color == Qt::transparent)
		{
			this->color = kDefaultColor;
		}
	}

	QIconEngine* clone() const override
	{
		return new IconEngine(*this);
	}

	void paint(QPainter* painter, const QRect& rect, QIcon::Mode mode, QIcon::State state) override
	{
		Q_UNUSED(state);

		QColor actualColor = (mode == QIcon::Disabled ? kDisabledColor : color);

        QSvgRenderer* renderer = getRenderer(name);
        if (renderer == nullptr)
		{
			return;
		}

        qreal dpr = painter->device()->devicePixelRatioF();
        QSize pixmapSize = rect.size() * dpr;

        QPixmap temp(pixmapSize);
        temp.setDevicePixelRatio(dpr);
        temp.fill(Qt::transparent);

        QPainter tempPainter(&temp);
        tempPainter.setRenderHint(QPainter::Antialiasing);
        tempPainter.setRenderHint(QPainter::SmoothPixmapTransform);

        QRect tempRect(QPoint(0, 0), rect.size());
        renderer->render(&tempPainter, tempRect);

        tempPainter.setCompositionMode(QPainter::CompositionMode_SourceIn);
        tempPainter.fillRect(tempRect, actualColor);

        painter->drawPixmap(rect, temp);
	}

	QPixmap pixmap(const QSize& size, QIcon::Mode mode, QIcon::State state) override
	{
		QPixmap pix = QPixmap(size);
		pix.fill(Qt::transparent);
		QPainter painter(&pix);
		QRect rect(QPoint(0, 0), size);
		paint(&painter, rect, mode, state);
		painter.end();
		return pix;
	}

private:
	QString name;
	QColor color;

	inline static const QColor kDefaultColor = QColor("#444");
	inline static const QColor kDisabledColor = QColor("#7b7b7b");

	static QMap<QString, QSvgRenderer*>& rendererCache()
	{
		static QMap<QString, QSvgRenderer*> cache;
		return cache;
	}

	static QSvgRenderer* getRenderer(const QString& name)
	{
		auto& cache = rendererCache();
		auto it = cache.find(name);
		if (it != cache.end())
		{
			return it.value();
		}

		it = cache.insert(name, new QSvgRenderer(QString(":/icons/%1.svg").arg(name)));
		return it.value();
	}
};

////////////////////////////////////////////////////////////////////////////////
QIcon Resource::icon(const QString& name, QColor color)
{
	return QIcon(new IconEngine(name, color));
}

////////////////////////////////////////////////////////////////////////////////
TEST_CASE("Constructor copy worked correctly")
{
    auto icon1 = IconEngine("icon-name", Qt::red);
    CHECK(icon1.name == "icon-name");
    CHECK(icon1.color == Qt::red);

    auto icon2 = IconEngine("icon-name2");
    CHECK(icon2.name == "icon-name2");
    CHECK(icon2.color == IconEngine::kDefaultColor);
}

////////////////////////////////////////////////////////////////////////////////
QString Resource::stylesheet()
{
	QString text;
	QFile file(":/style.css");
	if (file.open(QIODevice::ReadOnly))
	{
		text = QString::fromUtf8(file.readAll());
	}

	return text;
}