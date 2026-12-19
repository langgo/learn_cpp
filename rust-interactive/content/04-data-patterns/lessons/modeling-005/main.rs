struct Account {
    name: String,
    note: String,
    level: u32,
}

fn main() {
    let base = Account {
        name: String::from("Ana"),
        note: String::from("old"),
        level: 2,
    };
    let next = Account { note: String::from("new"), ..base };
    println!("{} {} {}", next.name, next.note, next.level);
    println!("{} {}", base.note, base.level);
}
