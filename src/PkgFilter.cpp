/*
 *   File name: PkgFilter.h
 *   Summary:	Package manager Support classes for QDirStat
 *   License:	GPL V2 - See file LICENSE for details.
 *
 *   Author:	Stefan Hundhammer <Stefan.Hundhammer@gmx.de>
 */

#include "PkgFilter.h"
#include "Logger.h"
#include "Exception.h"


using namespace QDirStat;


PkgFilter::PkgFilter( const QString & pattern,
                      FilterMode      filterMode ):
    SearchFilter( normalizedPattern( pattern ),
                  filterMode,
                  StartsWith )  // defaultFilterMode
{
    if ( _filterMode == Auto )
        guessFilterMode();

    if ( _filterMode == Wildcard )
        _regexp.setPatternSyntax( QRegExp::Wildcard );

    setCaseSensitive( _filterMode == ExactMatch );
}


QString PkgFilter::normalizedPattern( const QString & oldPattern ) const
{
    QString pattern = oldPattern;
    pattern = QRegExp( "^pkg:/*", Qt::CaseInsensitive ).removeIn( pattern );
    pattern = QRegExp( "/.*$" ).removeIn( pattern );

    if ( pattern != oldPattern )
    {
        logInfo() << "Normalizing pkg pattern \"" << oldPattern
                  <<  "\" to \"" << pattern << "\""
                  << endl;
    }

    return pattern;
}


bool PkgFilter::isPkgUrl( const QString & url )
{
    return url.startsWith( "pkg:", Qt::CaseInsensitive );
}


QString PkgFilter::url() const
{
    return QString( "pkg:/%1" ).arg( _pattern );
}
