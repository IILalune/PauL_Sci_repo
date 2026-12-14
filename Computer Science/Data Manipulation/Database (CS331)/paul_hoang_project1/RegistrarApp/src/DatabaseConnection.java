import java.io.File;
import java.sql.Connection;
import java.sql.DriverManager;
import javax.xml.parsers.DocumentBuilder;
import javax.xml.parsers.DocumentBuilderFactory;
import javax.xml.xpath.XPath;
import javax.xml.xpath.XPathFactory;
import org.w3c.dom.Document;

/** Reads XML settings and opens a connection to MySQL. */
public class DatabaseConnection {
    /**
     * Reads the XML settings and opens a connection to the MySQL database.
     * @return an open connection to the configured database
     * @throws Exception if the settings cannot be read or the connection fails
     */
    public static Connection openConnection() throws Exception {
  
        DocumentBuilderFactory factory = DocumentBuilderFactory.newInstance();
        DocumentBuilder builder = factory.newDocumentBuilder();
        File configFile = new File("configuration.xml");
        Document doc = builder.parse(configFile);
        XPathFactory xpathFactory = XPathFactory.newInstance();
        XPath xpath = xpathFactory.newXPath();

        // Each XPath describes the path from the root element to a value.
        String dbName = xpath.evaluate("/configuration/db/dbName", doc).trim();
        String user = xpath.evaluate("/configuration/db/user", doc).trim();
        String password = xpath.evaluate("/configuration/db/password", doc);

        if (dbName.isEmpty() || user.isEmpty()) {
            throw new Exception("Check the database settings in configuration.xml.");
        }

        String url = "jdbc:mysql://localhost/" + dbName;
        Connection conn = DriverManager.getConnection(url, user, password);
        return conn;
    }
}
