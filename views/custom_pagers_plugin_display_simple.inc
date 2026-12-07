<?php
/**
 * @file
 * Handler for 'custom_pagers_simple' display.
 */

/**
 * Display plugin for rendering custom pagers in a simple manner.
 */
class custom_pagers_plugin_display_simple extends views_plugin_display {
  /**
   * Executes the display plugin.
   *
   * @return string
   *   The rendered output.
   */
  public function execute() {
    return $this->view->render($this->display->id);
  }

  /**
   * Renders the display plugin.
   *
   * @return string
   *   The rendered output.
   */
  public function render() {
    return !empty($this->view->result) || !empty($this->view->style_plugin->definition['even empty']) ? $this->view->style_plugin->render($this->view->result) : '';
  }
}
