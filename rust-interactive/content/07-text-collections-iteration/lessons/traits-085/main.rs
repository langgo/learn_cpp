trait Lending {
    type Borrowed<'a>
    where
        Self: 'a;
    fn next(&mut self) -> Option<Self::Borrowed<'_>>;
}

struct Words {
    items: Vec<String>,
    pos: usize,
}

impl Lending for Words {
    type Borrowed<'a> = &'a str;

    fn next(&mut self) -> Option<&str> {
        let item = self.items.get(self.pos)?;
        let next = item.as_str();
        self.pos += 1;
        Some(next)
    }
}

fn main() {
    let mut words = Words { items: vec!["alpha".to_string(), "beta".to_string()], pos: 0 };
    let mut collected = Vec::new();
    while let Some(word) = words.next() {
        collected.push(word.to_string());
    }
    println!("collected={collected:?}");
}
