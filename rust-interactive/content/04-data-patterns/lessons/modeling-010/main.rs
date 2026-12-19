struct Package {
    label: String,
}

impl Package {
    fn into_label(self) -> String {
        self.label
    }
}

fn main() {
    let package = Package { label: String::from("west") };
    let label = package.into_label();
    println!("{}", label);
}
