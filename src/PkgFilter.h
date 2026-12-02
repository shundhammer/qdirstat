/*
 *   File name: PkgFilter.h
 *   Summary:	Package manager Support classes for QDirStat
 *   License:	GPL V2 - See file LICENSE for details.
 *
 *   Author:	Stefan Hundhammer <Stefan.Hundhammer@gmx.de>
 */

#ifndef PkgFilter_h
#define PkgFilter_h

#include <QString>
#include <QRegExp>

#include "LogStream.h"
#include "SearchFilter.h"


namespace QDirStat
{
    /**
     * Class to select packages from the complete set of installed packages.
     **/
    class PkgFilter: public SearchFilter
    {
    public:

        /**
         * Constructor: Create a package filter with the specified pattern and
         * filter mode. If the pattern is a package URL (i.e. if it starts with
         * "Pkg:" or "pkg:"), use only the relevant part of the URL:
         *
         * "pkg:wantedPkg"        -> "wantedPkg"
         * "pkg:/wantedPkg"       -> "wantedPkg"
         * "pkg:/wantedPkg/foo"   -> "wantedPkg"
         * "pkg:/wanted*Pkg/foo"  -> "wanted*Pkg"
         *
         * Filter mode "Auto" tries to guess a useful mode from the relevant
         * part of the URL:
         *
         * - If it's a fixed string without any wildcards, it uses
         *   "StartsWith".
         * - If it contains "*" wildcard characters, it uses "Wildcard".
         * - If it contains ".*" or "^" or "$", it uses "RegExp".
         * - If it starts with "=", it uses "ExactMatch".
         * - If it's empty (i.e. just "pkg:/"), it uses "SelectAll".
         **/
        PkgFilter( const QString & pattern,
                   FilterMode      filterMode = Auto );

        /**
         * Check if a URL is a package URL, i.e. if it starts with "pkg:" or
         * "pkg:".
         **/
        static bool isPkgUrl( const QString & url );

        /**
         * Return the pattern without the leading "pkg:/".
         **/
        const QString & pattern() const { return _pattern; }

        /**
         * Return the package URL including the leading "pkg:/".
         **/
        QString url() const;


    protected:

        /**
         * Normalize the pattern, i.e. remove any leading "pkg:" or "Pkg:/" and
         * any trailing part after any slashes, and return it.
         **/
        QString normalizedPattern( const QString & pattern ) const;

    };  // class PkgFilter


    inline LogStream & operator<< ( LogStream       & stream,
                                    const PkgFilter & filter )
    {
        stream << "<PkgFilter \""
               << filter.pattern()
               << "\" mode \""
               << SearchFilter::toString( filter.filterMode() ) << "\" "
               <<( filter.isCaseSensitive()? " case sensitive" : "" )
               << ">";

        return stream;
    }
}

#endif  // PkgFilter_h
