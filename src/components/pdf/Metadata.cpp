/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/Metadata.h"
using namespace pdf;
//------------------------------------------------------------------------------

#include <time.h>

using std::string;
using std::to_string;
//------------------------------------------------------------------------------

Metadata::Metadata():
    type("Metadata"),
    subtype("XML")
{
    parameters["Type"]    = &type;
    parameters["Subtype"] = &subtype;

    may_deflate = false;
}
//------------------------------------------------------------------------------

static string current_datetime()
{
    const time_t now = time(nullptr);
    char buf[32];
    const size_t len = strftime(buf, 32, "%Y-%m-%dT%H:%M:%SZ", gmtime(&now));
    return string(buf, len);
}
//------------------------------------------------------------------------------

static string escape(const string& data)
{
    string result;
    result.reserve(data.size());
    for(auto c : data){
        switch(c){
            // Don't escape the quotes: these are not attributes
            case '<':  result += "&lt;";   break;
            case '>':  result += "&gt;";   break;
            case '&':  result += "&amp;";  break;

            case '\t':
            case '\r':
            case '\n': result += c; break;

            default:
                if((unsigned char)c >= 0x20) result += c;
        }
    }
    return result;
}
//------------------------------------------------------------------------------

void Metadata::update()
{
    string creation_date = current_datetime();
    string app_name = "Gerber2PDF ";
    app_name += to_string(MAJOR_VERSION) + '.' + to_string(MINOR_VERSION);

    stream.clear();
    stream += "<?xpacket begin=\"\" id=\"W5M0MpCehiHzreSzNTczkc9d\"?>\n";
    stream += "<x:xmpmeta xmlns:x=\"adobe:ns:meta/\">\n";
    stream += "<rdf:RDF xmlns:rdf=\"http://www.w3.org/1999/02/22-rdf-syntax-ns#\">\n";
    stream += "<rdf:Description rdf:about=\"\"\n";
    stream += "    xmlns:dc=\"http://purl.org/dc/elements/1.1/\"\n";
    stream += "    xmlns:xmp=\"http://ns.adobe.com/xap/1.0/\"\n";
    stream += "    xmlns:pdf=\"http://ns.adobe.com/pdf/1.3/\">\n";

    if(!title.empty()){
        stream += "  <dc:title><rdf:Alt><rdf:li xml:lang=\"x-default\">"
                + escape(title)
                + "</rdf:li></rdf:Alt></dc:title>\n";
    }
    if(!author.empty()){
        stream += "  <dc:creator><rdf:Seq><rdf:li>"
                + escape(author)
                + "</rdf:li></rdf:Seq></dc:creator>\n";
    }
    if(!description.empty()){
        stream += "  <dc:description><rdf:Alt><rdf:li xml:lang=\"x-default\">"
                + escape(description)
                + "</rdf:li></rdf:Alt></dc:description>\n";
    }
    if(!keywords.empty()){
        stream += "  <pdf:Keywords>"
                + escape(keywords)
                + "</pdf:Keywords>\n";
    }
    stream += "  <xmp:CreatorTool>" + app_name           + "</xmp:CreatorTool>\n";
    stream += "  <pdf:Producer>"    + app_name           + "</pdf:Producer>\n";
    stream += "  <xmp:CreateDate>"  + current_datetime() + "</xmp:CreateDate>\n";

    stream += "</rdf:Description>\n";
    stream += "</rdf:RDF>\n";
    stream += "</x:xmpmeta>\n";
    stream += "<?xpacket end=\"r\"?>";
}
//------------------------------------------------------------------------------

