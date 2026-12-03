
package tests;

import base.BaseTest;
import pages.LoginPage;

public class LoginTest extends BaseTest {

    public void validLoginTest() {

        LoginPage loginPage = new LoginPage(driver);

        loginPage.login("standard_user", "secret_sauce");

        if (driver.getCurrentUrl().contains("inventory.html")) {
            System.out.println("Valid Login Test: PASSED");
        } else {
            System.out.println("Valid Login Test: FAILED");
        }
    }

    public void invalidLoginTest() {

        driver.get("https://www.saucedemo.com/");

        LoginPage loginPage = new LoginPage(driver);

        loginPage.login("invalid_user", "wrong_password");

        String error = loginPage.getErrorMessage();

        if (error.contains("Username and password do not match")) {
            System.out.println("Invalid Login Test: PASSED");
        } else {
            System.out.println("Invalid Login Test: FAILED");
        }
    }

    public static void main(String[] args) {

        LoginTest test = new LoginTest();

        try {
            test.setup();
            test.validLoginTest();
            test.invalidLoginTest();
        } finally {
            test.tearDown();
        }
    }
}
