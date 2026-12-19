use std::collections::HashMap;
use std::ffi::OsString;
use std::fmt;
use std::io::{self, Read, Write};
use std::path::{Path, PathBuf};

#[derive(Debug, PartialEq, Eq)]
pub struct Config {
    pub top: Option<usize>,
    pub file: Option<PathBuf>,
}

#[derive(Debug, PartialEq, Eq)]
pub enum ArgsError {
    DuplicateTop,
    MissingTop,
    InvalidTop,
    UnknownOption(OsString),
    ExtraFile,
}

impl fmt::Display for ArgsError {
    fn fmt(&self, formatter: &mut fmt::Formatter<'_>) -> fmt::Result {
        match self {
            Self::DuplicateTop => write!(formatter, "--top may appear only once"),
            Self::MissingTop => write!(formatter, "--top requires a positive integer"),
            Self::InvalidTop => write!(formatter, "--top requires a representable positive integer"),
            Self::UnknownOption(value) => write!(formatter, "unknown option: {}", value.to_string_lossy()),
            Self::ExtraFile => write!(formatter, "only one input file is accepted"),
        }
    }
}
impl std::error::Error for ArgsError {}

pub fn parse_args(args: impl IntoIterator<Item = OsString>) -> Result<Config, ArgsError> {
    let mut values = args.into_iter();
    let mut config = Config { top: None, file: None };
    while let Some(value) = values.next() {
        if value == "--top" {
            if config.top.is_some() { return Err(ArgsError::DuplicateTop); }
            let raw = values.next().ok_or(ArgsError::MissingTop)?;
            let number = raw.into_string().map_err(|_| ArgsError::InvalidTop)?;
            let top: usize = number.parse().map_err(|_| ArgsError::InvalidTop)?;
            if top == 0 { return Err(ArgsError::InvalidTop); }
            config.top = Some(top);
        } else if value.to_string_lossy().starts_with('-') {
            return Err(ArgsError::UnknownOption(value));
        } else if config.file.replace(PathBuf::from(value)).is_some() {
            return Err(ArgsError::ExtraFile);
        }
    }
    Ok(config)
}

pub fn read_input(file: Option<&Path>, mut input: impl Read) -> io::Result<String> {
    match file {
        Some(path) => std::fs::read_to_string(path),
        None => {
            let mut text = String::new();
            input.read_to_string(&mut text)?;
            Ok(text)
        }
    }
}

pub fn words(text: &str) -> Vec<String> {
    text.split_whitespace().map(str::to_lowercase).collect()
}

pub fn count_words(words: impl IntoIterator<Item = String>) -> HashMap<String, usize> {
    let mut counts = HashMap::new();
    for word in words {
        *counts.entry(word).or_insert(0) += 1;
    }
    counts
}

pub fn sort_counts(counts: HashMap<String, usize>) -> Vec<(String, usize)> {
    let mut rows: Vec<_> = counts.into_iter().collect();
    rows.sort_by(compare_counts);
    rows
}

pub fn write_rows(mut rows: Vec<(String, usize)>, top: Option<usize>, mut output: impl Write) -> io::Result<()> {
    if let Some(limit) = top { rows.truncate(limit); }
    for (word, count) in rows {
        writeln!(output, "{word} {count}")?;
    }
    Ok(())
}

pub fn execute(args: impl IntoIterator<Item = OsString>, input: impl Read, output: impl Write) -> Result<(), Box<dyn std::error::Error>> {
    let config = parse_args(args)?;
    let text = read_input(config.file.as_deref(), input).map_err(|error| {
        let source = config.file.as_ref().map_or_else(|| "stdin".to_owned(), |path| path.display().to_string());
        format!("cannot read {source}: {error}")
    })?;
    let rows = sort_counts(count_words(words(&text)));
    write_rows(rows, config.top, output)?;
    Ok(())
}

pub fn compare_counts(a:&(String,usize),b:&(String,usize))->std::cmp::Ordering{b.1.cmp(&a.1).then_with(|| a.0.cmp(&b.0))}
