trait Label {
    fn name(&self) -> String {
        format!("trait:{}", self.tag())
    }
    fn tag(&self) -> &'static str;
}

struct Doc;

impl Doc {
    fn name(&self) -> String {
        String::from("inherent")
    }
}

impl Label for Doc {
    fn tag(&self) -> &'static str {
        "doc"
    }
}

fn show<T: Label>(t: &T) -> String {
    t.name()
}

fn main() {
    let d = Doc;
    println!("{} {}", d.name(), show(&d));
}
