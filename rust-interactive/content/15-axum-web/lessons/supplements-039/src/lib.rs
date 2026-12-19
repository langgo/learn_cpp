use std::{collections::HashMap, sync::{Arc, Mutex}};
use axum::{Json, Router, extract::{Path, Query, State}, http::StatusCode,
    response::{IntoResponse, Response}, routing::get};
use serde::{Deserialize, Serialize};

#[derive(Clone, Debug, Serialize, Deserialize, PartialEq)]
pub struct Task { pub id: u64, pub title: String, pub done: bool }
#[derive(Deserialize)]
struct NewTask { title: String }
#[derive(Deserialize)]
struct Update { title: Option<String>, done: Option<bool> }
#[derive(Deserialize)]
struct Filter { limit: Option<usize> }
struct Store { next: u64, tasks: HashMap<u64, Task> }
#[derive(Clone)]
struct AppState { store: Arc<Mutex<Store>> }

enum AppError { EmptyTitle, Missing, IdExhausted }
impl IntoResponse for AppError {
    fn into_response(self) -> Response {
        let (status, message) = match self {
            Self::EmptyTitle => (StatusCode::BAD_REQUEST, "title required"),
            Self::Missing => (StatusCode::NOT_FOUND, "task missing"),
            Self::IdExhausted => (StatusCode::SERVICE_UNAVAILABLE, "id exhausted"),
        };
        (status, Json(serde_json::json!({"error": message}))).into_response()
    }
}
fn validate_title(title: &str) -> Result<(), AppError> {
    if title.trim().is_empty() { Err(AppError::EmptyTitle) } else { Ok(()) }
}
async fn create(State(state): State<AppState>, Json(input): Json<NewTask>)
    -> Result<(StatusCode, Json<Task>), AppError> {
    validate_title(&input.title)?;
    let task = {
        let mut store = state.store.lock().unwrap();
        let task = Task { id: store.next, title: input.title, done: false };
        store.next = store.next.checked_add(1).ok_or(AppError::IdExhausted)?;
        store.tasks.insert(task.id, task.clone());
        task
    };
    Ok((StatusCode::CREATED, Json(task)))
}
async fn list(State(state): State<AppState>, Query(filter): Query<Filter>) -> Json<Vec<Task>> {
    let mut rows: Vec<Task> = state.store.lock().unwrap().tasks.values().cloned().collect();
    rows.sort_by_key(|task| task.id);
    if let Some(limit) = filter.limit { rows.truncate(limit); }
    Json(rows)
}
async fn show(State(state): State<AppState>, Path(id): Path<u64>) -> Result<Json<Task>, AppError> {
    let task = state.store.lock().unwrap().tasks.get(&id).cloned().ok_or(AppError::Missing)?;
    Ok(Json(task))
}
const VALIDATE_BEFORE_UPDATE: bool = true;
async fn update(State(state): State<AppState>, Path(id): Path<u64>, Json(input): Json<Update>)
    -> Result<Json<Task>, AppError> {
    if VALIDATE_BEFORE_UPDATE {
        if let Some(title) = input.title.as_deref() { validate_title(title)?; }
    }
    let mut store = state.store.lock().unwrap();
    let task = store.tasks.get_mut(&id).ok_or(AppError::Missing)?;
    if let Some(title) = input.title { task.title = title; }
    if let Some(done) = input.done { task.done = done; }
    if !VALIDATE_BEFORE_UPDATE { validate_title(&task.title)?; }
    Ok(Json(task.clone()))
}
const REMOVE_ON_DELETE: bool = true;
async fn remove(State(state): State<AppState>, Path(id): Path<u64>) -> Result<StatusCode, AppError> {
    let mut store = state.store.lock().unwrap();
    let removed = if REMOVE_ON_DELETE { store.tasks.remove(&id) } else { store.tasks.get(&id).cloned() };
    removed.ok_or(AppError::Missing)?;
    Ok(StatusCode::NO_CONTENT)
}
pub fn app() -> Router {
    let state = AppState { store: Arc::new(Mutex::new(Store { next: 1, tasks: HashMap::new() })) };
    Router::new().route("/tasks", get(list).post(create))
        .route("/tasks/{id}", get(show).patch(update).delete(remove)).with_state(state)
}
