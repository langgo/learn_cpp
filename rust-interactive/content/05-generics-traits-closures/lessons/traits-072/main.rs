use std::fmt;

struct Secret(String);

impl fmt::Debug for Secret {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        f.write_str("Secret(***)")
    }
}

#[derive(Debug)]
struct Account {
    user: String,
    password: Secret,
}

impl Account {
    fn password(&self) -> &str {
        &self.password.0
    }
}

fn main() {
    let account = Account {
        user: String::from("ada"),
        password: Secret(String::from("hunter2")),
    };
    println!("user={}", account.user);
    println!("{account:?}");
    println!("password={}", account.password());
}
