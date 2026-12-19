struct Item {
    r#type: String,
    count: u32,
}

impl Item {
    fn new(r#type: &str, count: u32) -> Self {
        Self { r#type: r#type.to_string(), count }
    }

    fn r#match(&self) -> &str {
        &self.r#type
    }
}

fn main() {
    let item = Item::new("report", 2);
    let Item { r#type, count } = &item;
    let r#fn = "ok";
    println!("field={} method={} bound={} count={} raw_fn={}", item.r#type, item.r#match(), r#type, count, r#fn);
}
